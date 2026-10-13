#include "vulkan.hpp"
#include "command_pool/command_pool.hpp"
#include "setup/vsetup.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vulkan_functions.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <ioilib/utils/print.hpp>
#include <vector>

static VkSemaphoreCreateInfo semaphoreInfo{
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
};

static VkSemaphoreCreateInfo semaphoreInfoBinary{
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .flags = VK_SEMAPHORE_TYPE_BINARY};

static VkFenceCreateInfo fenceInfo{
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT,
};

VulkanRenderer::VulkanRenderer(WindowWithVulkanAndGL *win) {
  this->mWindow = win;
}

void VulkanRenderer::init(size_t idx, bool *avail) {
  this->mSetup = VSetup::create(this, idx, avail);
  if (!*avail) {
    return;
  }

  auto inst = window()->vk_instance();

  auto device = setup()->logical_device();
  auto physDevice = setup()->physical_device();

  VmaVulkanFunctions vkFunctions = {
      ._vkGetInstanceProcAddr = IL_VK_TABLE._vkGetInstanceProcAddr,
      ._vkGetDeviceProcAddr = IL_VK_TABLE._vkGetDeviceProcAddr,
  };

  VmaAllocatorCreateInfo vmaInfo = {
      .physicalDevice = physDevice,
      .device = device,
      .pVulkanFunctions = &vkFunctions,
      .instance = inst,
  };

  VK_CMD(vmaCreateAllocator(&vmaInfo, &mAllocator));

  this->mSwapchain = Swapchain::create(this);

  auto format = this->mSwapchain->format();

  // now we create multiple command pools, semaphores, and fences, based on how
  // many frames are in flight.

  auto win = window();

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    VK_CMD(vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                             &mImageAvaliableSemaphores[i]));
    VK_CMD(vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                             &mRenderFinishedSemaphores[i]));
    VK_CMD(vkCreateFence(device, &fenceInfo, nullptr, &mInFlightFences[i]));
    auto vtex = reinterpret_cast<VulkanTexture *>(
        load_texture_blank(win->width(), win->height()));
    vtex->mReady = true;
    mFrametextures.push_back(vtex);

    mCommandPools[i] = CommandPool::create(this);
  }

  this->mPFNvkCmdBeginRenderingKHR =
      (PFN_vkCmdBeginRendering)vkGetDeviceProcAddr(mSetup->logical_device(),
                                                   "vkCmdBeginRenderingKHR");
  this->mPFNvkCmdEndRenderingKHR = (PFN_vkCmdEndRendering)vkGetInstanceProcAddr(
      inst, "vkCmdEndRenderingKHR");

  this->mFullySetup = true;

  mDummyTexture = this->load_texture_blank(win->width(), win->height());
  mDummyTexture->set_filter(TextureFilter::Point);
  mDummyTexture->set_shader(default_shader());
  std::vector<uint8_t> data(win->width() * win->height() * 4, 255);
  this->update_texture(mDummyTexture, data);
}

VulkanRenderer::~VulkanRenderer() {
  auto device = this->setup()->logical_device();

  delete this->mSwapchain;

  for (int i = 0; i < mFrametextures.size(); i++) {
    delete reinterpret_cast<VulkanTexture *>(mFrametextures[i]);
  }

  if (this->mShader != nullptr) [[likely]] {
    delete this->mShader;
  }

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    vkDestroySemaphore(device, mImageAvaliableSemaphores[i], nullptr);
    vkDestroySemaphore(device, mRenderFinishedSemaphores[i], nullptr);
    vkDestroyFence(device, mInFlightFences[i], nullptr);
  }
}

// frame textures are allocated in steps of this, so that a window being
// dragged bigger doesn't reallocate them on every pixel.
#define FRAMETEXTURE_GRANULARITY 256

static int frametexture_capacity(int needed, int current) {
  // reuse the current allocation if it fits and isn't wastefully big
  // (hysteresis, so dragging back and forth over a boundary doesn't thrash)
  if (needed <= current && needed * 2 > current) {
    return current;
  }
  return ((needed + FRAMETEXTURE_GRANULARITY - 1) / FRAMETEXTURE_GRANULARITY) *
         FRAMETEXTURE_GRANULARITY;
}

void VulkanRenderer::resize() {
  auto win = window();
  auto width = win->width();
  auto height = win->height();

  // recreate swapchain (this waits for the device to go idle). on wayland the
  // buffer size is the surface size, so this has to happen on every resize.
  this->mSwapchain->recreate();

  // the frame textures only need to be at least as big as the swapchain;
  // draws are mapped by the texture's own size and the blit to the swapchain
  // only copies the swapchain's extent out of the top-left corner.
  for (int i = 0; i < mFrametextures.size(); i++) {
    auto vtex = reinterpret_cast<VulkanTexture *>(mFrametextures[i]);
    auto newWidth = frametexture_capacity(width, vtex->width());
    auto newHeight = frametexture_capacity(height, vtex->height());
    if (newWidth != vtex->width() || newHeight != vtex->height()) {
      vtex->resize(this, newWidth, newHeight);
    }
  }

  // the shader's pipeline doesn't need reloading: viewport/scissor are dynamic
  // state and recreate() keeps the same format, so it doesn't depend on size.
  // set_shader still (re)creates the framebuffers on the non-dynamic-rendering
  // path, since the swapchain's image views changed.
  if (this->mShader != nullptr) [[likely]] {
    this->set_shader(this->mShader);
  }

  this->mKnownWidth = width;
  this->mKnownHeight = height;
}
