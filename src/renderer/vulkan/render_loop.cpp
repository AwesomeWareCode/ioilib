#include "command_pool/command_pool.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vertex/vertex.hpp"
#include "vulkan.hpp"
#include <cmath>
#include <cstdint>
#include <vulkan/vulkan_core.h>

VkCommandBufferBeginInfo beginInfo{
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
};

void VulkanRenderer::begin_rendering() {

  auto device = mSetup->logical_device();
  auto swapExtent = mSwapchain->extent();

  swapExtent.width = mWindow->width();
  swapExtent.height = mWindow->height();

  vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                  UINT64_MAX);

  vkResetFences(device, 1, &mInFlightFences[mFrameNumber]);

  vkAcquireNextImageKHR(device, mSwapchain->swapchain(), UINT64_MAX,
                        mImageAvaliableSemaphores[mFrameNumber], VK_NULL_HANDLE,
                        &mImageIndex);

  mCommandPools[mFrameNumber]->reset_command_buffer();
  mCommandPools[mFrameNumber]->begin_command_buffer(&beginInfo, mImageIndex);

  VkViewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = (float)swapExtent.width,
      .height = (float)swapExtent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  mCommandPools[mFrameNumber]->set_viewport(0, 1, &viewport);

  VkRect2D scissor{
      .offset = {0, 0},
      .extent = swapExtent,
  };

  mCommandPools[mFrameNumber]->set_scissor(0, 1, &scissor);

  mCommandPools[mFrameNumber]->transition_image(
      mSwapchain->images_mut()->at(mImageIndex), VK_IMAGE_LAYOUT_UNDEFINED,
      VK_IMAGE_LAYOUT_GENERAL);
};

void VulkanRenderer::set_shader(Shader *shader) {
  this->mShader = shader;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);
  VkExtent2D extent = this->mSwapchain->extent();

  // Recreate the framebuffers.
  auto device = mSetup->logical_device();
  for (int i = 0; i < mFramebuffers.size(); i++) {
    auto framebuffer = mFramebuffers.at(i);

    vkDestroyFramebuffer(device, framebuffer, nullptr);

    if (this->mImageViews.at(i) == nullptr) {
      continue;
    }
    VkImageView attachments[] = {**this->mImageViews.at(i)};

    VkFramebufferCreateInfo framebufferInfo{
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .attachmentCount = 1,
        .pAttachments = attachments,
        .width = extent.width,
        .height = extent.height,
        .layers = 1,
    };

    if (vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                            &mFramebuffers[i]) != VK_SUCCESS) {
      panic("failed to create framebuffer!");
    }
  }
}

void VulkanRenderer::begin_shader_mode() {
  auto swapExtent = mSwapchain->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  VkRenderPassBeginInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
      .renderPass = vshader->mRenderPass->inner(),
      .framebuffer = mFramebuffers[mImageIndex],
      .renderArea =
          {
              .offset = {0, 0},
              .extent = swapExtent,
          },
  };
  mCommandPools[mFrameNumber]->begin_render_pass(&renderInfo,
                                                 VK_SUBPASS_CONTENTS_INLINE);

  mCommandPools[mFrameNumber]->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                             vshader->mPipeline);

  VkBuffer vertexBuffers[] = {**mVertexBuffer};
  VkDeviceSize offsets[] = {0};
  mCommandPools[mFrameNumber]->bind_vertex_buffers(0, 1, vertexBuffers,
                                                   offsets);
}

void VulkanRenderer::end_shader_mode() {
  mCommandPools[mFrameNumber]->draw(mVertices.size(), 1, 0, 0);
  mCommandPools[mFrameNumber]->end_render_pass();
}

void VulkanRenderer::reset_shader() { mShader = nullptr; }

void VulkanRenderer::end_rendering() {
  mCommandPools[mFrameNumber]->transition_image(
      mSwapchain->images_mut()->at(mImageIndex), VK_IMAGE_LAYOUT_GENERAL,
      VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

  mCommandPools[mFrameNumber]->end_command_buffer();

  auto commandBuffer = mCommandPools[mFrameNumber]->buffer();

  VkSubmitInfo submitInfo{};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

  VkSemaphore waitSemaphores[] = {mImageAvaliableSemaphores[mFrameNumber]};
  VkPipelineStageFlags waitStages[] = {
      VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
  submitInfo.waitSemaphoreCount = 1;
  submitInfo.pWaitSemaphores = waitSemaphores;
  submitInfo.pWaitDstStageMask = waitStages;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;

  VkSemaphore signalSemaphores[] = {mRenderFinishedSemaphores[mFrameNumber]};
  submitInfo.signalSemaphoreCount = 1;
  submitInfo.pSignalSemaphores = signalSemaphores;

  if (vkQueueSubmit(mSetup->graphics_queue(), 1, &submitInfo,
                    mInFlightFences[mFrameNumber]) != VK_SUCCESS) {
    panic("failed to submit draw command buffer!");
  }

  VkPresentInfoKHR presentInfo{};
  presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

  presentInfo.waitSemaphoreCount = 1;
  presentInfo.pWaitSemaphores = signalSemaphores;

  VkSwapchainKHR swapChains[] = {mSwapchain->swapchain()};
  presentInfo.swapchainCount = 1;
  presentInfo.pSwapchains = swapChains;
  presentInfo.pImageIndices = &mImageIndex;

  presentInfo.pResults = nullptr; // Optional

  vkQueuePresentKHR(mSetup->present_queue(), &presentInfo);

  auto now = std::chrono::high_resolution_clock::now();
  const std::chrono::duration<double> diff = now - mFrameTimer;
  this->mFPS = roundf((1.0 / diff.count()) * 10.0) / 10.0;

  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  mFrameNumber += 1;
  if (mFrameNumber >= 10) {
    mFrameNumber = 0;
  }
};

void VulkanRenderer::clear_background(Color color) {
  VkClearColorValue clearValue = {
      (float)color.r / 255.0f,
      (float)color.g / 255.0f,
      (float)color.b / 255.0f,
      (float)color.a / 255.0f,
  };

  VkImageSubresourceRange clearRange = (VkImageSubresourceRange){
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = VK_REMAINING_MIP_LEVELS,
      .baseArrayLayer = 0,
      .layerCount = VK_REMAINING_ARRAY_LAYERS,
  };

  this->mCommandPools[mFrameNumber]->clear_color_image(
      mSwapchain->images_mut()->at(mImageIndex), VK_IMAGE_LAYOUT_GENERAL,
      &clearValue, 1, &clearRange);
};