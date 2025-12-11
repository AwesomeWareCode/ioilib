#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

void VulkanRenderer::draw_framebuffer_as_quad(VulkanRenderer *self) {
  auto swapExtent = self->mSwapchain->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(self->mShader);

  auto destTexture = reinterpret_cast<VulkanTexture *>(self->mSelTex);

  VkRenderPassBeginInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
      .renderPass = vshader->mRenderPass,
      .framebuffer = self->mFramebuffers[self->mImageIndex],
      .renderArea =
          {
              .offset = {0, 0},
              .extent = swapExtent,
          },

      .clearValueCount = 1,
      .pClearValues = &self->mClearColor,
  };

  vkCmdBeginRenderPass(self->command_pool()->buffer(), &renderInfo,
                       VK_SUBPASS_CONTENTS_INLINE);

  vkCmdBindPipeline(self->command_pool()->buffer(),
                    VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipeline);

  VkViewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = (float)swapExtent.width,
      .height = (float)swapExtent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  vkCmdSetViewport(self->command_pool()->buffer(), 0, 1, &viewport);

  VkRect2D scissor{
      .offset = {0, 0},
      .extent = swapExtent,
  };

  vkCmdSetScissor(self->command_pool()->buffer(), 0, 1, &scissor);

  auto buffer = vshader->vertex_buffer();
  VkBuffer indexBuffer = buffer->indexBuffer->buffer;
  VkDeviceSize offsets[] = {0};

  vkCmdBindVertexBuffers(self->command_pool()->buffer(), 0, 1,
                         &buffer->vertexBuffer->buffer, offsets);
  vkCmdBindIndexBuffer(self->command_pool()->buffer(), indexBuffer, 0,
                       VK_INDEX_TYPE_UINT16);

  if (self->mImageIndex < vshader->mDescSets.size()) {
    // vkCmdBindDescriptorSets(
    //     self->command_pool()->buffer(), VK_PIPELINE_BIND_POINT_GRAPHICS,
    //     vshader->mPipelineLayout, 0, 1,
    //     &vshader->mDescSets.at(self->mImageIndex), 0, nullptr);

    // self->command_pool()->untransition_image_vtex(vtexture);
    // vkCmdDrawIndexed(self->command_pool()->buffer(), 6, 1, 0, 0, 0);
  }

  vkCmdEndRenderPass(self->command_pool()->buffer());
};

void VulkanRenderer::draw_framebuffer_as_blit(VulkanRenderer *self) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(self->mSelTex);

  self->command_pool()->transition_image_vtex(
      vtexture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  self->command_pool()->transition_image_swapchain(
      self->mCurrentSwapchainImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  auto destWidth = (int32_t)self->mSwapchain->width();
  auto destHeight = (int32_t)self->mSwapchain->height();

  VkImageBlit blitRegion{
      .srcSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .srcOffsets = {{
                         destWidth,
                         destHeight,
                         0,
                     },
                     {0, 0, 1}},
      .dstSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .dstOffsets = {{
                         destWidth,
                         destHeight,
                         0,
                     },
                     {0, 0, 1}},
  };
  vkCmdBlitImage(
      self->command_pool()->buffer(), vtexture->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, self->mCurrentSwapchainImage->image,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);
  self->command_pool()->untransition_image_vtex(vtexture);
  self->command_pool()->untransition_image_swapchain(
      self->mCurrentSwapchainImage);
};
