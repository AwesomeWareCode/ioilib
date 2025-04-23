/**
  Functions for initializing/closing the Vulkan window
*/

#include "../utils/utils.hpp"
#include "../utils/vk_mem_alloc.h"
#include "renderer.hpp"
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

VulkanRenderer::VulkanRenderer(WindowWithVulkan *window) {
  this->mWindow = window;
  this->mRenderWidth = window->width();
  this->mRenderHeight = window->height();

  this->mSwapchainImages = std::vector<VkImage>();
  this->mSwapchainImages.resize(20);

  this->vk_init();

  this->vk_swapchain_configure(mWindow->width(), mWindow->height());

  this->vk_init_commands();
  this->vk_init_sync_structures();

  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  this->mCurrentFramebuffer = this->mFrameBuffer->mImage;
}

VulkanRenderer::~VulkanRenderer() {
  vkDeviceWaitIdle(mDevice);
  for (int i = 0; i < FRAME_OVERLAP; i++) {
    vkDestroyCommandPool(mDevice, mFrames[i].mCommandPool, nullptr);
  }

  this->vk_destroy_swapchain();

  vkDestroyDevice(mDevice, nullptr);

  vmaDestroyAllocator(mAllocator);
}

void VulkanRenderer::vk_init() {
  // vulkan 1.3 features
  VkPhysicalDeviceVulkan13Features features{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
  features.dynamicRendering = true;
  features.synchronization2 = true;

  // vulkan 1.2 features
  VkPhysicalDeviceVulkan12Features features12{
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
  features12.bufferDeviceAddress = true;
  features12.descriptorIndexing = true;

  // Use VkBootstrap to select a GPU.
  vkb::PhysicalDeviceSelector selector{mWindow->vkb()};

  vkb::PhysicalDevice physicalDevice = selector.set_minimum_version(1, 3)
                                           .set_required_features_13(features)
                                           .set_required_features_12(features12)
                                           .set_surface(mWindow->vk_surface())
                                           .select()
                                           .value();

  // create the final vulkan device
  vkb::Device vkbDevice = vkb::DeviceBuilder{physicalDevice}.build().value();
  mDevice = vkbDevice.device;
  mChosenGPU = physicalDevice.physical_device;

  mGraphicsQueue = vkbDevice.get_queue(vkb::QueueType::graphics).value();
  mGraphicsQueueFamily =
      vkbDevice.get_queue_index(vkb::QueueType::graphics).value();

  VmaAllocatorCreateInfo allocInfo = (VmaAllocatorCreateInfo){
      .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
      // .flags = 0,
      .physicalDevice = mChosenGPU,
      .device = mDevice,
      .instance = mWindow->vk_instance(),
  };
  vmaCreateAllocator(&allocInfo, &mAllocator);
}

void VulkanRenderer::vk_swapchain_configure(uint32_t width, uint32_t height) {
  vkb::SwapchainBuilder swapchainBuilder{mChosenGPU, mDevice,
                                         mWindow->vk_surface()};

  mSwapchainImageFormat = VK_FORMAT_B8G8R8A8_UNORM;

  swapchainBuilder.set_desired_format(
      VkSurfaceFormatKHR{.format = mSwapchainImageFormat,
                         .colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR});

  if (mWindow->flags().vsyncHint) {
    swapchainBuilder.set_desired_present_mode(VK_PRESENT_MODE_FIFO_KHR);
  } else {
    swapchainBuilder.set_desired_present_mode(VK_PRESENT_MODE_MAILBOX_KHR);
  }

  // use vsync present mode
  swapchainBuilder.set_desired_extent(width, height)
      .add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT);

  vkb::Swapchain vkbSwapchain = swapchainBuilder.build().value();

  mSwapchainExtent = vkbSwapchain.extent;

  mSwapchain = vkbSwapchain.swapchain;
  mSwapchainImages = vkbSwapchain.get_images().value();
  mSwapchainImageViews = vkbSwapchain.get_image_views().value();

  mFrameBuffer = new VulkanTexture(
      &mAllocator, mDevice, width - WINDOW_WIDTH_MOD,
      height - WINDOW_HEIGHT_MOD, 1, VK_FORMAT_R16G16B16A16_SFLOAT);

  mWindowBorderFrameBuffer = new VulkanTexture(
      &mAllocator, mDevice, width, height, 1, VK_FORMAT_R16G16B16A16_SFLOAT);
}

void VulkanRenderer::vk_destroy_swapchain() {
  vkDestroySwapchainKHR(mDevice, mSwapchain, nullptr);

  for (int i = 0; i < mSwapchainImageViews.size(); i++) {
    vkDestroyImageView(mDevice, mSwapchainImageViews[i], nullptr);
  }
}

VulkanRenderer::FrameData &VulkanRenderer::cur_frame() {
  return mFrames[mFrameNumber % FRAME_OVERLAP];
}

void VulkanRenderer::vk_init_commands() {
  // create a command pool. we want the pool to allow for resetting of
  // individual command buffers.
  VkCommandPoolCreateInfo commandPoolInfo = (VkCommandPoolCreateInfo){
      .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
      .pNext = nullptr,
      .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
      .queueFamilyIndex = mGraphicsQueueFamily,
  };

  for (int i = 0; i < FRAME_OVERLAP; i++) {
    vkCreateCommandPool(mDevice, &commandPoolInfo, NULL,
                        &mFrames[i].mCommandPool);

    // allocate the default command buffer we'll use for rendering
    VkCommandBufferAllocateInfo cmdAllocInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext = nullptr,
        .commandPool = mFrames[i].mCommandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };

    vkAllocateCommandBuffers(mDevice, &cmdAllocInfo,
                             &mFrames[i].mCommandBuffer);
  }
}

void VulkanRenderer::vk_init_sync_structures() {
  // create syncronization structures

  // one fence to control when the gpu has finished rendering the frame.
  // we want the fence to start signalled so we can wait on it on the first
  // frame
  VkFenceCreateInfo fenceCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
      .pNext = nullptr,
      .flags = VK_FENCE_CREATE_SIGNALED_BIT,
  };

  // and two semaphores to syncronize rendering with swapchain
  VkSemaphoreCreateInfo semaphoreCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
  };

  for (int i = 0; i < FRAME_OVERLAP; i++) {
    vkCreateFence(mDevice, &fenceCreateInfo, nullptr, &mFrames[i].mFence);

    vkCreateSemaphore(mDevice, &semaphoreCreateInfo, nullptr,
                      &mFrames[i].mSwapchainSemaphore);

    vkCreateSemaphore(mDevice, &semaphoreCreateInfo, nullptr,
                      &mFrames[i].mRenderSemaphore);
  }
}
