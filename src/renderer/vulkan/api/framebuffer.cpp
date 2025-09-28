#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"

void VulkanRenderer::draw_framebuffer_as_quad(VulkanRenderer *self) {
  auto swapExtent = self->mSwapchain->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(self->mShader);

  auto destTexture = reinterpret_cast<VulkanTexture *>(self->mSelTex);

  VkRenderPassBeginInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
      .renderPass = vshader->mRenderPass->inner(),
      .framebuffer = self->mFramebuffers[self->mImageIndex],
      .renderArea =
          {
              .offset = {0, 0},
              .extent = swapExtent,
          },

      .clearValueCount = 1,
      .pClearValues = &self->mClearColor,
  };

  self->command_pool()->begin_render_pass(&renderInfo,
                                          VK_SUBPASS_CONTENTS_INLINE);

  self->command_pool()->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                      vshader->mPipeline);

  VkViewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = (float)swapExtent.width,
      .height = (float)swapExtent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  self->command_pool()->set_viewport(0, 1, &viewport);

  VkRect2D scissor{
      .offset = {0, 0},
      .extent = swapExtent,
  };

  self->command_pool()->set_scissor(0, 1, &scissor);

  auto buffer = vshader->vertex_buffer();
  VkBuffer indexBuffer = buffer->indexBuffer->buffer;
  VkDeviceSize offsets[] = {0};

  self->command_pool()->bind_vertex_buffers(0, 1, &buffer->vertexBuffer->buffer,
                                            offsets);
  self->command_pool()->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

  if (self->mImageIndex < vshader->mDescSets.size()) {
    self->command_pool()->bind_descriptor_sets(
        VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipelineLayout, 0, 1,
        &vshader->mDescSets.at(self->mImageIndex), 0, nullptr);

    self->command_pool()->draw_indexed(6, 1, 0, 0, 0);
  }

  self->command_pool()->end_render_pass();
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
  self->command_pool()->blit_image(
      vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
      self->mCurrentSwapchainImage->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
      1, &blitRegion, VK_FILTER_NEAREST);
  self->command_pool()->untransition_image_vtex(vtexture);
  self->command_pool()->untransition_image_swapchain(
      self->mCurrentSwapchainImage);
};
