#include "command_pool/command_pool.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "memory/memory.hpp"
#include "shader/buffer/vertex.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vulkan.hpp"
#include <cmath>
#include <cstdint>
#include <vulkan/vulkan_core.h>

void VulkanRenderer::begin_rendering() {
  auto device = mSetup->logical_device();
  auto swapExtent = mSwapchain->extent();

  // swapExtent.width = mWindow->width();
  // swapExtent.height = mWindow->height();

  mCommandPool->set_current(mFrameNumber);

  vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                  UINT64_MAX);

  vkResetFences(device, 1, &mInFlightFences[mFrameNumber]);

  vkAcquireNextImageKHR(device, mSwapchain->swapchain(), UINT64_MAX,
                        mImageAvaliableSemaphores[mFrameNumber], VK_NULL_HANDLE,
                        &mImageIndex);

  mCommandPool->reset_command_buffer();
  mCommandPool->begin_command_buffer(&COMMON_COMMAND_BUFFER_BEGIN_INFO,
                                     mImageIndex);

  mSelTex = mFrametextures.at(mImageIndex);

  mCommandPool->transition_image(
      reinterpret_cast<VulkanTexture *>(mSelTex)->mImage,
      VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);
};

void VulkanRenderer::set_shader(Shader *shader) {
  this->mShader = shader;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);
  VkExtent2D extent = this->mSwapchain->extent();

  // Recreate the framebuffers.
  auto device = mSetup->logical_device();
  for (int i = 0; i < mFramebuffers.size(); i++) {
    auto framebuffer = mFramebuffers.at(i);

    vkDestroyFramebuffer(device, framebuffer, &gAllocator);

    VkImageView attachments[] = {
        this->swapchain()->images_mut()->at(i)->mImageView};

    VkFramebufferCreateInfo framebufferInfo{
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .attachmentCount = 1,
        .pAttachments = attachments,
        .width = extent.width,
        .height = extent.height,
        .layers = 1,
    };

    if (vkCreateFramebuffer(device, &framebufferInfo, &gAllocator,
                            &mFramebuffers[i]) != VK_SUCCESS) {
      panic("failed to create framebuffer!");
    }
  }
}

VkClearValue clearColor = {
    0.0f,
    0.0f,
    0.0f,
    0.0f,
};

void VulkanRenderer::begin_shader_mode() {
  if (mShader != nullptr) {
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

        .clearValueCount = 1,
        .pClearValues = &clearColor,
    };
    mCommandPool->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

    mCommandPool->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                vshader->mPipeline);

    VkViewport viewport{
        .x = 0.0f,
        .y = 0.0f,
        .width = (float)swapExtent.width,
        .height = (float)swapExtent.height,
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    mCommandPool->set_viewport(0, 1, &viewport);

    VkRect2D scissor{
        .offset = {0, 0},
        .extent = swapExtent,
    };

    mCommandPool->set_scissor(0, 1, &scissor);
  }
}

void VulkanRenderer::end_shader_mode() {
  if (mShader != nullptr) {
    auto vshader = reinterpret_cast<VulkanShader *>(mShader);
    VkBuffer vertexBuffers[] = {
        vshader->mVertexBuffer->vertex_buffer()->mBuffer};
    VkDeviceSize offsets[] = {0};
    VkBuffer indexBuffer = vshader->mVertexBuffer->indice_buffer()->mBuffer;
    mCommandPool->bind_vertex_buffers(0, 1, vertexBuffers, offsets);
    mCommandPool->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

    if (mImageIndex < vshader->mDescSets.size()) {
      mCommandPool->bind_descriptor_sets(
          VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipelineLayout, 0, 1,
          &vshader->mDescSets.at(mImageIndex), 0, nullptr);

      mCommandPool->draw_indexed(6, 1, 0, 0, 0);
    }

    mCommandPool->end_render_pass();
  }
}

void VulkanRenderer::reset_shader() {
  mShader = nullptr;

  // // destroy the framebuffers.
  // auto device = mSetup->logical_device();
  // for (int i = 0; i < mFramebuffers.size(); i++) {
  //   auto framebuffer = mFramebuffers.at(i);

  //   vkDestroyFramebuffer(device, framebuffer, &gAllocator);
  // }
}

void VulkanRenderer::end_rendering() {
  // If there's a shader, draw the current framebuffer as a quad
  if (mShader != nullptr) {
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

        .clearValueCount = 1,
        .pClearValues = &clearColor,
    };
    mCommandPool->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

    mCommandPool->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                vshader->mPipeline);

    VkViewport viewport{
        .x = 0.0f,
        .y = 0.0f,
        .width = (float)swapExtent.width,
        .height = (float)swapExtent.height,
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    mCommandPool->set_viewport(0, 1, &viewport);

    VkRect2D scissor{
        .offset = {0, 0},
        .extent = swapExtent,
    };

    mCommandPool->set_scissor(0, 1, &scissor);
    VkBuffer vertexBuffers[] = {
        vshader->mVertexBuffer->vertex_buffer()->mBuffer};
    VkDeviceSize offsets[] = {0};
    VkBuffer indexBuffer = vshader->mVertexBuffer->indice_buffer()->mBuffer;

    mCommandPool->bind_vertex_buffers(0, 1, vertexBuffers, offsets);
    mCommandPool->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

    if (mImageIndex < vshader->mDescSets.size()) {
      mCommandPool->bind_descriptor_sets(
          VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipelineLayout, 0, 1,
          &vshader->mDescSets.at(mImageIndex), 0, nullptr);

      mCommandPool->draw_indexed(6, 1, 0, 0, 0);
    }

    mCommandPool->end_render_pass();
  } else {
    // Otherwise, we wanna blit the framebuffer directly onto the swapchain,
    // which is bad practice but in this case we want something that works.
    VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(mSelTex);
    auto destImage = mSwapchain->images_mut()->at(mImageIndex);

    mCommandPool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

    mCommandPool->transition_image(destImage->mImage, VK_IMAGE_LAYOUT_GENERAL,
                                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    VkImageBlit blitRegion{
        .srcOffsets = {{
            mWindow->width(),
            mWindow->height(),
            0,
        }},

        .dstOffsets = {{
            mWindow->width(),
            mWindow->height(),
            0,
        }},

        .srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .srcSubresource.baseArrayLayer = 0,
        .srcSubresource.layerCount = 1,
        .srcSubresource.mipLevel = 0,

        .dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .dstSubresource.baseArrayLayer = 0,
        .dstSubresource.layerCount = 1,
        .dstSubresource.mipLevel = 0,
    };

    mCommandPool->blit_image(
        vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        destImage->mImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion,
        VK_FILTER_NEAREST);

    mCommandPool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_GENERAL,
                                   VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

    mCommandPool->transition_image(destImage->mImage,
                                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                   VK_IMAGE_LAYOUT_GENERAL);
  }

  mCommandPool->end_command_buffer();

  auto commandBuffer = mCommandPool->buffer();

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
  if (mFrameNumber >= MAX_FRAMES_IN_FLIGHT) {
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

  this->mCommandPool->clear_color_image(
      reinterpret_cast<VulkanTexture *>(mSelTex)->mImage,
      VK_IMAGE_LAYOUT_GENERAL, &clearValue, 1, &clearRange);
};