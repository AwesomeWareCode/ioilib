#include "command_pool/command_pool.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "setup/vsetup.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vulkan.hpp"
#include <cassert>
#include <cstddef>
#include <fstream>
#include <memory>
#include <sys/mman.h>
#include <vector>
#include <vulkan/vulkan_core.h>

VkSemaphoreCreateInfo semaphoreInfo{
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
};

VkFenceCreateInfo fenceInfo{
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT,
};

std::vector<uint32_t> load_file(std::string filename) {
  // open the file. With cursor at the end
  std::ifstream file(filename, std::ios::ate | std::ios::binary);

  if (!file.is_open()) {
    println("ERROR: {} not found\n", filename.c_str());
    exit(0);
  }

  // find what the size of the file is by looking up the location of the cursor
  // because the cursor is at the end, it gives the size directly in bytes
  size_t fileSize = (size_t)file.tellg();

  // spirv expects the buffer to be on uint32, so make sure to reserve a int
  // vector big enough for the entire file
  std::vector<uint32_t> buffer(fileSize / sizeof(uint32_t));

  // put file cursor at beginning
  file.seekg(0);

  // load the entire file into the buffer
  file.read((char *)buffer.data(), fileSize);

  // now that the file is loaded into the buffer, we can close it
  file.close();

  return buffer;
}

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) { this->mWindow = win; }

void VulkanRenderer::init(size_t idx) {
  std::shared_ptr<VulkanRenderer> th = std::shared_ptr<VulkanRenderer>(this);

  this->mSetup = VSetup::create(th, idx);

  auto device = setup()->logical_device();
  auto physDevice = setup()->physical_device();

  VmaAllocatorCreateInfo vmaInfo = {
      .physicalDevice = physDevice,
      .device = device,
      .instance = window()->vk_instance(),
  };

  VK_CMD(vmaCreateAllocator(&vmaInfo, &mAllocator));

  th->mAllocator = this->mAllocator;

  this->mSwapchain = Swapchain::create(this);

  auto swapImages = this->mSwapchain->images();
  auto format = this->mSwapchain->format();

  this->mFramebuffers.resize(MAX_FRAMES_IN_FLIGHT);

  // now we create multiple command pools, semaphores, and fences, based on how
  // many frames are in flight.

  this->mImageAvaliableSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
  this->mRenderFinishedSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
  this->mInFlightFences.resize(MAX_FRAMES_IN_FLIGHT);

  this->mCommandPool = CommandPool::create(th);

  for (auto tex : this->mLoadedTextures) {
    auto vtex = reinterpret_cast<VulkanTexture *>(tex);
    if (!vtex->mReady) {
      this->mCommandPool->transition_image(
          vtex->mImage, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);
      vtex->mReady = true;
    }
  }

  auto win = window();

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    VK_CMD(vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                             &mImageAvaliableSemaphores[i]));
    VK_CMD(vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                             &mRenderFinishedSemaphores[i]));
    VK_CMD(vkCreateFence(device, &fenceInfo, nullptr, &mInFlightFences[i]));
    mFrametextures.push_back(load_texture_blank(win->width(), win->height()));
  }

  this->mKnownWidth = win->width();
  this->mKnownHeight = win->height();
}

VulkanRenderer::~VulkanRenderer() {
  auto device = this->setup()->logical_device();

  delete this->mSwapchain;

  for (int i = 0; i < mFrametextures.size(); i++) {
    delete reinterpret_cast<VulkanTexture *>(mFrametextures[i]);
  }

  if (this->mShader != nullptr) {
    delete this->mShader;
  }

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    vkDestroySemaphore(device, mImageAvaliableSemaphores[i], nullptr);
    vkDestroySemaphore(device, mRenderFinishedSemaphores[i], nullptr);
    vkDestroyFence(device, mInFlightFences[i], nullptr);
  }
}

void VulkanRenderer::resize() {
  auto device = this->setup()->logical_device();
  auto win = window();

  VK_CMD(vkDeviceWaitIdle(device));

  // recreate swapchain
  delete this->mSwapchain;
  this->mSwapchain = Swapchain::create(this);

  // recreate frame textures
  for (int i = 0; i < mFrametextures.size(); i++) {
    delete reinterpret_cast<VulkanTexture *>(mFrametextures[i]);
    mFrametextures[i] = load_texture_blank(win->width(), win->height());
  }

  // recreate shader (if we have one)
  if (this->mShader != nullptr) {
    auto vshader = reinterpret_cast<VulkanShader *>(this->mShader);
    vshader->reload();
    this->set_shader(vshader);
  }

  for (auto tex : mLoadedTextures) {
    auto vtexture = reinterpret_cast<VulkanTexture *>(tex);
    if (vtexture->mShader == nullptr) {
      continue;
    }

    auto vshader = reinterpret_cast<VulkanShader *>(vtexture->mShader);
    vshader->reload();
    vtexture->set_shader(vshader);

    for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
      vkDestroyFramebuffer(device, vtexture->mFramebuffers[i], nullptr);
      vtexture->mFramebuffers[i] = NULL;

      auto img = reinterpret_cast<VulkanTexture *>(mFrametextures[i]);

      VkImageView attachments[] = {img->mImageView};

      VkFramebufferCreateInfo framebufferInfo{
          .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
          .renderPass = vshader->mRenderPass->inner(),
          .attachmentCount = 1,
          .pAttachments = attachments,
          .width = (uint32_t)img->width(),
          .height = (uint32_t)img->height(),
          .layers = 1,
      };

      VK_CMD(vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                                 &vtexture->mFramebuffers[i]));

      assert(vtexture->mFramebuffers[i]);
    }
  }
}

size_t VulkanRenderer::gpu_num() { return mSetup->physical_device_num(); };
// void VulkanRenderer::set_gpu(size_t idx) { mSetup->set_physical_device(idx);
// }; std::string VulkanRenderer::gpu_name(size_t idx) {
//   if (mSetup->physical_device_num() >= idx) {
//     return
//     mSetup->get_physical_device_name(mSetup->physical_devices().at(idx));
//   } else {
//     return "(none)";
//   }
// }