/**
  Functions pertaining to setting up and executing the Vulkan render loop
*/
#include <cmath>
#include <ioilib/types.hpp>

#include "renderer.hpp"
#include <vulkan/vulkan_core.h>

/**
  Renderer loop
*/
void VulkanRenderer::begin_rendering() {
  if (mRenderWidth != this->mWindow->width() ||
      mRenderHeight != this->mWindow->height()) {
    this->vk_resize();
  }

  // pause until the gpu finishes rendering the last frame.
  // timeout after 1 second
  vkWaitForFences(mDevice, 1, &cur_frame().mFence, true, SECONDS_TO_NANO(1));
  vkResetFences(mDevice, 1, &cur_frame().mFence);

  // Get the next image to render to in the swapchain
  VkResult e = vkAcquireNextImageKHR(mDevice, mSwapchain, SECONDS_TO_NANO(1),
                                     cur_frame().mSwapchainSemaphore, nullptr,
                                     &mSwapchainImageIndex);

  /// This error implies we need to rebuild the swapchain.
  if (e == VK_ERROR_OUT_OF_DATE_KHR) {
    this->vk_resize();
  }

  VkCommandBuffer cmd = cur_frame().mCommandBuffer;

  // reset the command buffer to begin recording again.
  vkResetCommandBuffer(cmd, 0);

  // begin command buffer recording.
  // We might get a small speedup if we can specify that this buffer will only
  // be submitted and executed once.
  VkCommandBufferBeginInfo cmdBeginInfo = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
      .pNext = nullptr,
      .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
      .pInheritanceInfo = nullptr,
  };

  vkBeginCommandBuffer(cmd, &cmdBeginInfo);

  mDrawExtent.width = mFrameBuffer->mImageExtent.width - WINDOW_WIDTH_MOD;
  mDrawExtent.height = mFrameBuffer->mImageExtent.height - WINDOW_HEIGHT_MOD;
  mSwapchainExtent.width = mFrameBuffer->mImageExtent.width - WINDOW_WIDTH_MOD;
  mSwapchainExtent.height =
      mFrameBuffer->mImageExtent.height - WINDOW_HEIGHT_MOD;

  this->vk_image_transition(cmd, mFrameBuffer->mImage,
                            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);

  vk_image_transition(cmd, mSwapchainImages.at(mSwapchainImageIndex),
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  this->window_border_start_render();
}

void VulkanRenderer::end_rendering() {
  this->window_border_render();
  this->window_border_end_render();

  auto cmd = cur_frame().mCommandBuffer;

  // The next two draw calls should go directly to the swapchain instead of the
  // framebuffer.
  this->mCurrentFramebuffer = mSwapchainImages.at(mSwapchainImageIndex);

  this->draw_texture(mWindowBorderFrameBuffer,
                     Rectangle(0, 0, (float)mWindowBorderExtent.width,
                               (float)mWindowBorderExtent.height),
                     Rectangle(0, 0, (float)mWindowBorderExtent.width,
                               (float)mWindowBorderExtent.height),
                     (Vec2){0, 0}, 0.0, Color::from_rgb(0, 0, 0, 255));

  this->draw_texture(
      mFrameBuffer,
      Rectangle(0, 0, (float)mDrawExtent.width, (float)mDrawExtent.height),
      Rectangle(WINDOW_WIDTH_MOD, WINDOW_HEIGHT_MOD * 1.5,
                (float)mSwapchainExtent.width, (float)mSwapchainExtent.height),
      (Vec2){0, 0}, 0.0, Color::from_rgb(0, 0, 0, 255));

  // set swapchain image layout to Present so we can show it on the screen
  vk_image_transition(cmd, mSwapchainImages.at(mSwapchainImageIndex),
                      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                      VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

  // Calls outside of this should go to the framebuffer.
  this->mCurrentFramebuffer = mFrameBuffer->mImage;

  // finalize the command buffer (we can no longer add commands, but it can now
  // be executed)
  vkEndCommandBuffer(cmd);

  vk_image_submit();

  vk_image_present();

  auto now = std::chrono::high_resolution_clock::now();
  const std::chrono::duration<double> diff = now - mFrameTimer;
  this->mFPS = floor(((double)mFrameNumber / diff.count()) / 10) * 10;
  mFrameNumber = 0;
  this->mFrameTimer = std::chrono::high_resolution_clock::now();
}

/**
  Transition the swapchain image into a drawable layout
*/
void VulkanRenderer::vk_image_transition(VkCommandBuffer cmd, VkImage image,
                                         VkImageLayout curLayout,
                                         VkImageLayout newLayout) {
  // mask for the part of the image we want to change
  VkImageAspectFlags aspectMask =
      (newLayout == VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL)
          ? VK_IMAGE_ASPECT_DEPTH_BIT
          : VK_IMAGE_ASPECT_COLOR_BIT;

  // the pipeline barrier that we use to change the image layout
  VkImageMemoryBarrier2 imgBarrier{
      .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
      .pNext = nullptr,
      .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
      .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT,
      .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
      .dstAccessMask =
          VK_ACCESS_2_MEMORY_WRITE_BIT | VK_ACCESS_2_MEMORY_READ_BIT,

      .oldLayout = curLayout,
      .newLayout = newLayout,
      .image = image,
      // this controls what part of the image we want to change.
      // for now, it's at the default
      .subresourceRange =
          {
              .aspectMask = aspectMask,
              .baseMipLevel = 0,
              .levelCount = VK_REMAINING_MIP_LEVELS,
              .baseArrayLayer = 0,
              .layerCount = VK_REMAINING_ARRAY_LAYERS,
          },
  };

  VkDependencyInfo depInfo = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                              .pNext = nullptr,
                              .imageMemoryBarrierCount = 1,
                              .pImageMemoryBarriers = &imgBarrier};

  vkCmdPipelineBarrier2(cmd, &depInfo);
}

void VulkanRenderer::vk_image_submit() {
  auto cmd = cur_frame().mCommandBuffer;

  // prepare the submission to the queue.
  // we want to wait on the mPresentSemaphore, as that semaphore is signaled
  // when the swapchain is ready we will signal the mRenderSemaphore, to signal
  // that rendering has finished
  VkCommandBufferSubmitInfo cmdinfo = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
      .pNext = nullptr,
      .commandBuffer = cmd,
      .deviceMask = 0,
  };

  VkSemaphoreSubmitInfo waitInfo = {
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
      .pNext = nullptr,
      .semaphore = cur_frame().mSwapchainSemaphore,
      .value = 1,
      .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR,
      .deviceIndex = 0,
  };
  VkSemaphoreSubmitInfo signalInfo = {
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
      .pNext = nullptr,
      .semaphore = cur_frame().mRenderSemaphore,
      .value = 1,
      .stageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT,
      .deviceIndex = 0,
  };

  VkSubmitInfo2 submit = (VkSubmitInfo2){
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
      .pNext = nullptr,

      .waitSemaphoreInfoCount = 1,
      .pWaitSemaphoreInfos = &waitInfo,

      .commandBufferInfoCount = 1,
      .pCommandBufferInfos = &cmdinfo,

      .signalSemaphoreInfoCount = 1,
      .pSignalSemaphoreInfos = &signalInfo,

  };

  // submit command buffer to the queue and execute it.
  // mRenderFence will now block until the graphic commands finish execution
  vkQueueSubmit2(mGraphicsQueue, 1, &submit, cur_frame().mFence);
}

void VulkanRenderer::vk_image_present() {
  VkPresentInfoKHR presentInfo = (VkPresentInfoKHR){
      .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
      .pNext = nullptr,
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = &cur_frame().mRenderSemaphore,
      .swapchainCount = 1,
      .pSwapchains = &mSwapchain,
      .pImageIndices = &mSwapchainImageIndex,
  };

  VkResult e = vkQueuePresentKHR(mGraphicsQueue, &presentInfo);
  if (e == VK_ERROR_OUT_OF_DATE_KHR) {
    this->vk_resize();
  }

  mFrameNumber += 1;
}

void VulkanRenderer::vk_resize() {
  vkDeviceWaitIdle(mDevice);

  vk_destroy_swapchain();

  vk_swapchain_configure(mWindow->width(), mWindow->height());

  this->mRenderWidth = mWindow->width();
  this->mRenderHeight = mWindow->height();

  mResizeRequested = false;
}