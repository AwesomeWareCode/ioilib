#include "command_pool/command_pool.hpp"
#include "ioilib/types.hpp"
#include "memory/memory.hpp"
#include "setup/vsetup.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vulkan.hpp"
#include <cassert>
#include <cstddef>
#include <fstream>
#include <memory>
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

void VulkanRenderer::init() {
  std::shared_ptr<VulkanRenderer> th = std::shared_ptr<VulkanRenderer>(this);

  this->mSetup = VSetup::create(th);

  auto device = setup()->logical_device();
  auto physDevice = setup()->physical_device();

  VmaAllocatorCreateInfo vmaInfo = {
      .physicalDevice = physDevice,
      .device = device,
      .instance = window()->vk_instance(),
  };

  if (vmaCreateAllocator(&vmaInfo, &mAllocator) != VK_SUCCESS) {
    panic("failed to create allocator");
  };

  th->mAllocator = this->mAllocator;

  this->mSwapchain = Swapchain::create(th);

  auto swapImages = this->mSwapchain->images_mut();
  auto format = this->mSwapchain->format();

  this->mFramebuffers.resize(swapImages->size());

  // now we create multiple command pools, semaphores, and fences, based on how
  // many frames are in flight.

  this->mImageAvaliableSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
  this->mRenderFinishedSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
  this->mInFlightFences.resize(MAX_FRAMES_IN_FLIGHT);

  this->mCommandPool = CommandPool::create(th);

  auto win = window();

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (vkCreateSemaphore(device, &semaphoreInfo, &gAllocator,
                          &mImageAvaliableSemaphores[i]) != VK_SUCCESS ||
        vkCreateSemaphore(device, &semaphoreInfo, &gAllocator,
                          &mRenderFinishedSemaphores[i]) != VK_SUCCESS ||
        vkCreateFence(device, &fenceInfo, &gAllocator, &mInFlightFences[i]) !=
            VK_SUCCESS) {
      panic("failed to create semaphores!");
    }
    mFrametextures.push_back(load_texture_blank(win->width(), win->height()));
  }

  this->mKnownWidth = win->width();
  this->mKnownHeight = win->height();
}

VulkanRenderer::~VulkanRenderer() {
  auto device = this->setup()->logical_device();

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    vkDestroySemaphore(device, mImageAvaliableSemaphores[i], &gAllocator);
    vkDestroySemaphore(device, mRenderFinishedSemaphores[i], &gAllocator);
    vkDestroyFence(device, mInFlightFences[i], &gAllocator);
  }
}

void VulkanRenderer::resize() {
  auto device = this->setup()->logical_device();
  auto win = window();

  vkDeviceWaitIdle(device);

  // recreate swapchain
  delete this->mSwapchain;
  this->mSwapchain = Swapchain::create(std::shared_ptr<VulkanRenderer>(this));

  // recreate frame textures
  for (int i = 0; i < mFrametextures.size(); i++) {
    free(mFrametextures.at(i));
    mFrametextures[i] = load_texture_blank(win->width(), win->height());
  }

  // recreate shader (if we have one)
  if (this->mShader != nullptr) {
    auto shader = reinterpret_cast<VulkanShader *>(this->mShader);
    auto newShader = this->load_shader(shader->vertBuffer, shader->fragBuffer);
    delete this->mShader;
    this->set_shader(newShader);
  }

  println("resize");
}