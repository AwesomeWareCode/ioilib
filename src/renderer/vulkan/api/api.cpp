#include "../command_pool/command_pool.hpp"
#include "../shader/buffer/vertex.hpp"
#include "../shader/shader.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include "../vulkan_functions.h"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <ioilib/types.hpp>
#include <ioilib/utils/panic.hpp>

static VkCommandBufferBeginInfo COMMON_COMMAND_BUFFER_BEGIN_INFO{
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
};

void VulkanRenderer::begin_rendering() {
  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  auto device = mSetup->logical_device();

  auto winWidth = window()->width();
  auto winHeight = window()->height();

  if (this->window()->flags().windowResizable &&
          this->mKnownWidth != winWidth ||
      this->mKnownHeight != winHeight) {
    this->resize();
    winWidth = window()->width();
    winHeight = window()->height();
  }

  VK_CMD(vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                         UINT64_MAX));

  VK_CMD(vkResetFences(device, 1, &mInFlightFences[mFrameNumber]));

  this->mCurrentSwapchainImage =
      this->mSwapchain->acquire(mImageAvaliableSemaphores[mFrameNumber]);

  VK_CMD(vkResetCommandBuffer(command_pool()->buffer(), 0));
  VK_CMD(vkBeginCommandBuffer(command_pool()->buffer(),
                              &COMMON_COMMAND_BUFFER_BEGIN_INFO));

  this->mImageIndex = this->mCurrentSwapchainImage->index;

  // the frame texture is only used within this frame's submission, so it's
  // per frame in flight (guarded by the fence above), not per swapchain image.
  this->begin_texture_render(mFrametextures.at(mFrameNumber));
};

void VulkanRenderer::end_rendering() {
  execute_draw_commands();
  execute_meta_commands();
  clear_commands();

  this->end_texture_render();

  auto commandPool = command_pool();

  // make the frame texture's writes visible to the blit.
  commandPool->transition_image_vtex(
      reinterpret_cast<VulkanTexture *>(mFrametextures.at(mFrameNumber)),
      VK_IMAGE_LAYOUT_GENERAL);

  // mCurrentSwapchainImage is shared between all swapchain images, so its
  // tracked layout isn't this image's. we overwrite the whole thing anyway,
  // so discard whatever was there.
  commandPool->transition_image(this->mCurrentSwapchainImage->image,
                                VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
  this->mCurrentSwapchainImage->register_cur_layout(
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
  this->draw_framebuffer_as_blit();
  commandPool->transition_image_swapchain(this->mCurrentSwapchainImage,
                                          VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

  vkEndCommandBuffer(command_pool()->buffer());

  auto commandBuffer = commandPool->buffer();

  VkSubmitInfo submitInfo{};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

  // the swapchain image is first touched by a transfer (the blit), which
  // ALL_GRAPHICS doesn't cover.
  VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_ALL_COMMANDS_BIT};
  submitInfo.waitSemaphoreCount = 1;
  submitInfo.pWaitSemaphores = &mImageAvaliableSemaphores[mFrameNumber];
  submitInfo.pWaitDstStageMask = waitStages;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;

  submitInfo.signalSemaphoreCount = 1;
  submitInfo.pSignalSemaphores = &mRenderFinishedSemaphores[mFrameNumber];

  VK_CMD(vkQueueSubmit(mSetup->graphics_queue(), 1, &submitInfo,
                       mInFlightFences[mFrameNumber]));

  VkPresentInfoKHR presentInfo{};
  presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

  VkSwapchainKHR swapChains = mSwapchain->swapchain();

  presentInfo.waitSemaphoreCount = 1;
  presentInfo.pWaitSemaphores = &mRenderFinishedSemaphores[mFrameNumber];
  presentInfo.swapchainCount = 1;
  presentInfo.pSwapchains = &swapChains;
  presentInfo.pImageIndices = &mImageIndex;

  presentInfo.pResults = nullptr; // Optional

  auto res = vkQueuePresentKHR(mSetup->present_queue(), &presentInfo);

  auto now = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> diff = now - mFrameTimer;

  while (diff.count() <= mMaxTime) {
    now = std::chrono::high_resolution_clock::now();
    diff = now - mFrameTimer;
  }

  this->mFPS = roundf((1.0 / diff.count()) * 10.0) / 10.0;

  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  mFrameNumber = (mFrameNumber + 1) % MAX_FRAMES_IN_FLIGHT;
};

void VulkanRenderer::set_shader(Shader *shader) {
  this->mShader = shader;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);
  VkExtent2D extent = this->mSwapchain->extent();
  auto imageCount = this->swapchain()->imageCount();
  auto imageViews = this->swapchain()->views();

  // Recreate the framebuffers (if dynamic rendering).
  if (!mPFNvkCmdBeginRenderingKHR) {
    auto device = mSetup->logical_device();
    for (int i = 0; i < imageCount; i++) {
      if (mFramebuffers[i] != NULL) {
        vkDestroyFramebuffer(device, mFramebuffers[i], nullptr);
      }

      VkImageView attachments[] = {imageViews[i]};
      VkFramebufferCreateInfo framebufferInfo{
          .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
          .renderPass = vshader->mRenderPass,
          .attachmentCount = 1,
          .pAttachments = attachments,
          .width = extent.width,
          .height = extent.height,
          .layers = 1,
      };

      VK_CMD(vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                                 &mFramebuffers[i]));
    }
  }
  // mDrawFunc = draw_framebuffer_as_quad;
}

void VulkanRenderer::reset_shader() {
  mShader = nullptr;
  // mDrawFunc = draw_framebuffer_as_blit;
}

void VulkanRenderer::clear_background(Color color) {
  mCommandBufferMutex.lock();
  mCommands.push_back(
      VRC::clear_background_cmd(mSelTex, VRCT::ClearBackground(color)));
  mCommandBufferMutex.unlock();
};

void VulkanRenderer::draw_texture_opt(TextureOptions options) {
  mCommandBufferMutex.lock();
  if (!options.texture) {
    options.texture = mDummyTexture;
  }
  mCommands.push_back(
      VRC::draw_texture_cmd(mSelTex, new VRCT::DrawTexture(options)));
  mCommandBufferMutex.unlock();
};

void VulkanRenderer::begin_texture_render(Texture *target) {
  mSelTextureStack.push_back(target);
  mSelTex = mSelTextureStack.back();
};

void VulkanRenderer::end_texture_render() {
  if (mSelTextureStack.size() <= 1) {
    return;
  }
  mSelTextureStack.pop_back();
  mSelTex = mSelTextureStack.back();
};

int64_t VulkanRenderer::fps() { return mFPS; };
void VulkanRenderer::set_target_fps(int64_t fps) {
  mMaxTime = 1.0 / (double)fps;
};

void VulkanRenderer::screenshot(void (*f)(Image *)) {
  mCommandBufferMutex.lock();
  mCommands.push_back(VRC::screenshot(VRCT::Screenshot(f)));
  mCommandBufferMutex.unlock();
}
