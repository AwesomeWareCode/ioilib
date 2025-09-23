#include "command_pool/command_pool.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "shader/buffer/vertex.hpp"
#include "shader/shader.hpp"
#include "texture/texture.hpp"
#include "vkcmd.hpp"
#include "vulkan.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vulkan/vulkan_core.h>

void VulkanRenderer::begin_rendering() {
  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  auto device = mSetup->logical_device();
  auto swapExtent = mSwapchain->extent();

  auto winWidth = window()->width();
  auto winHeight = window()->height();

  VK_CMD(vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                         UINT64_MAX));

  // other stuff that needs to be waited on the fence

  for (auto framebuffer : command_pool()->framebuffers) {
    vkDestroyFramebuffer(mSetup->logical_device(), framebuffer, nullptr);
  }
  command_pool()->framebuffers.erase(command_pool()->framebuffers.begin(),
                                     command_pool()->framebuffers.end());

  VK_CMD(vkResetFences(device, 1, &mInFlightFences[mFrameNumber]));

  this->mCurrentSwapchainImage =
      this->mSwapchain->acquire(mImageAvaliableSemaphores[mFrameNumber]);

  command_pool()->reset_command_buffer();
  command_pool()->begin_command_buffer(&COMMON_COMMAND_BUFFER_BEGIN_INFO,
                                       mImageIndex);

  this->begin_texture_render(mFrametextures.at(mImageIndex));

  command_pool()->transition_image(this->mCurrentSwapchainImage->image,
                                   VK_IMAGE_LAYOUT_UNDEFINED,
                                   VK_IMAGE_LAYOUT_GENERAL);

  this->mImageIndex = this->mCurrentSwapchainImage->index;
};

void VulkanRenderer::set_shader(Shader *shader) {
  this->mShader = shader;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);
  VkExtent2D extent = this->mSwapchain->extent();
  auto imageCount = this->swapchain()->imageCount();
  auto imageViews = this->swapchain()->views();

  // Recreate the framebuffers.
  auto device = mSetup->logical_device();
  for (int i = 0; i < imageCount; i++) {
    if (mFramebuffers[i] != NULL) {
      vkDestroyFramebuffer(device, mFramebuffers[i], nullptr);
    }

    VkImageView attachments[] = {imageViews[i]};
    VkFramebufferCreateInfo framebufferInfo{
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .attachmentCount = 1,
        .pAttachments = attachments,
        .width = extent.width,
        .height = extent.height,
        .layers = 1,
    };

    VK_CMD(vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                               &mFramebuffers[i]));
  }
  mDrawFunc = draw_framebuffer_as_quad;
}

void VulkanRenderer::reset_shader() {
  mShader = nullptr;
  mDrawFunc = draw_framebuffer_as_blit;
}

void VulkanRenderer::end_rendering() {
  execute_commands();

  for (auto tex : this->mLoadedTextures) {
    reinterpret_cast<VulkanTexture *>(tex)->mBufferIndex = 0;
  }
  this->draw_framebuffer_as_blit(this);
  this->end_texture_render();

  command_pool()->transition_image(this->mCurrentSwapchainImage->image,
                                   VK_IMAGE_LAYOUT_GENERAL,
                                   VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

  command_pool()->end_command_buffer();

  auto commandBuffer = command_pool()->buffer();

  VkSubmitInfo submitInfo{};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

  VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT};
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
  // println("image index was: {}", mImageIndex);
  // println("frame number: {}", mFrameNumber);
};

void VulkanRenderer::clear_background(Color color) {
  mCommands.push_back(
      VRC::clear_background_cmd(mSelTex, VRCT::ClearBackground(color)));
};

void VulkanRenderer::draw_texture_opt(TextureOptions options) {
  mCommands.push_back(
      VRC::draw_texture_cmd(mSelTex, VRCT::DrawTexture(options)));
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

  self->command_pool()->transition_image(vtexture->mImage,
                                         VK_IMAGE_LAYOUT_GENERAL,
                                         VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  self->command_pool()->transition_image(self->mCurrentSwapchainImage->image,
                                         VK_IMAGE_LAYOUT_GENERAL,
                                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  auto destWidth = (int32_t)self->mSwapchain->width();
  auto destHeight = (int32_t)self->mSwapchain->height();
  /* if (destWidth >= destImage->width()) {
     destWidth = destImage->width();
   }
   if (destHeight >= destImage->height()) {
     destHeight = destImage->height();
   }*/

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
  self->command_pool()->transition_image(vtexture->mImage,
                                         VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                         VK_IMAGE_LAYOUT_GENERAL);
  self->command_pool()->transition_image(self->mCurrentSwapchainImage->image,
                                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                         VK_IMAGE_LAYOUT_GENERAL);
};

void VulkanRenderer::execute_commands() {
  auto swapExtent = mSwapchain->extent();

  Shader *curTexShader = nullptr;
  Texture *curDstTexture = nullptr;
  Texture *curTexture = nullptr;

  for (VRC cmd : mCommands) {
    switch (cmd.type) {
    case VRC::Type::ClearBackground: {
      Color color = cmd.variant.a.color;
      auto texture = cmd.variant.b.opts.texture;
      VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);
      auto destImage = reinterpret_cast<VulkanTexture *>(cmd.dstTexture);

      VkClearColorValue clearValue = {
          (float)color.r / 255.0f,
          (float)color.g / 255.0f,
          (float)color.b / 255.0f,
          (float)color.a / 255.0f,
      };

      VkImageSubresourceRange clearRange = VkImageSubresourceRange({
          .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
          .baseMipLevel = 0,
          .levelCount = VK_REMAINING_MIP_LEVELS,
          .baseArrayLayer = 0,
          .layerCount = VK_REMAINING_ARRAY_LAYERS,
      });

      command_pool()->clear_color_image(destImage->mImage,
                                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                        &clearValue, 1, &clearRange);
      break;
    }
    case VRC::Type::DrawTexture: {
      auto texture = cmd.variant.b.opts.texture;
      auto destImage = reinterpret_cast<VulkanTexture *>(cmd.dstTexture);

      VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);

      if (vtexture->mShader == nullptr) {
        vtexture->draw_blit(cmd.variant.b.opts, destImage);
      } else {
        if (vtexture->mShader != curTexShader ||
            cmd.dstTexture != curDstTexture) {
          if (curTexShader != nullptr) {
            end_tex_render_pass();
          }
          start_tex_render_pass(vtexture, cmd.dstTexture);
          if (vtexture->mShader != curTexShader) {
            curTexShader = vtexture->mShader;
          }
          if (cmd.dstTexture != curDstTexture) {
            curDstTexture = cmd.dstTexture;
          }
        }
        command_pool()->transition_image(vtexture->mImage,
                                         VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                                         VK_IMAGE_LAYOUT_GENERAL);
        vtexture->draw_quads(cmd.variant.b.opts, destImage);
      }
      break;
    }
    case VRC::Type::UpdateTexture: {
      if (curTexShader != nullptr) {
        end_tex_render_pass();
        curTexShader = nullptr;
      }
      auto vtex = reinterpret_cast<VulkanTexture *>(cmd.variant.c.texture);
      VkBufferImageCopy region{};
      region.bufferOffset = 0;
      region.bufferRowLength = 0;
      region.bufferImageHeight = 0;

      region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      region.imageSubresource.mipLevel = 0;
      region.imageSubresource.baseArrayLayer = 0;
      region.imageSubresource.layerCount = 1;

      region.imageOffset = {0, 0, 0};
      region.imageExtent = {(uint32_t)vtex->width(), (uint32_t)vtex->height(),
                            1};

      command_pool()->copy_buffer_to_image(vtex->mBuffer->buffer, vtex->mImage,
                                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                           1, &region);
      break;
    }
    case VRC::Type::TextureCopy: {
      auto srcTexture =
          reinterpret_cast<VulkanTexture *>(cmd.variant.d.srcTexture);
      auto destTexture =
          reinterpret_cast<VulkanTexture *>(cmd.variant.d.destTexture);
      auto source = cmd.variant.d.source;
      auto dest = cmd.variant.d.dest;
      printf("texture copy %p %p (%0.2f %0.2f) (%0.2f %0.2f)", srcTexture,
             destTexture, source.x, source.y, dest.x, dest.y);

      VkImageCopy blitRegion = {
          .srcSubresource =
              {
                  .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                  .mipLevel = 0,
                  .baseArrayLayer = 0,
                  .layerCount = 1,
              },
          .srcOffset = VkOffset3D({(int)source.x, (int)source.y, 0}),
          .dstSubresource =
              {
                  .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                  .mipLevel = 0,
                  .baseArrayLayer = 0,
                  .layerCount = 1,
              },
          .dstOffset = VkOffset3D({(int)dest.x, (int)dest.y, 0}),
          .extent = VkExtent3D({(uint32_t)srcTexture->width(),
                                (uint32_t)srcTexture->height(), 1})};

      command_pool()->transition_image(srcTexture->mImage,
                                       VK_IMAGE_LAYOUT_UNDEFINED,
                                       VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

      command_pool()->transition_image(destTexture->mImage,
                                       VK_IMAGE_LAYOUT_UNDEFINED,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
      command_pool()->copy_image(
          srcTexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
          destTexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
          &blitRegion);

      command_pool()->transition_image(
          destTexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
          VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

      command_pool()->transition_image(srcTexture->mImage,
                                       VK_IMAGE_LAYOUT_UNDEFINED,
                                       VK_IMAGE_LAYOUT_GENERAL);
      break;
    }
    case VRC::Type::None: {
      break;
    }
    };
  }
  if (curTexShader != nullptr) {
    end_tex_render_pass();
  }

  mCommands.resize(0);
}

void VulkanRenderer::start_tex_render_pass(Texture *tex, Texture *destTex) {
  auto extent = swapchain()->extent();
  auto vtexture = reinterpret_cast<VulkanTexture *>(tex);
  auto vshader = reinterpret_cast<VulkanShader *>(vtexture->mShader);

  if (vshader != nullptr) {
    auto device = setup()->logical_device();

    auto img = reinterpret_cast<VulkanTexture *>(destTex);

    VkFramebuffer framebuffer;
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

    VK_CMD(
        vkCreateFramebuffer(device, &framebufferInfo, nullptr, &framebuffer));

    if (extent.width > img->width()) {
      extent.width = img->width();
    }
    if (extent.height > img->height()) {
      extent.height = img->height();
    }

    VkRenderPassBeginInfo renderInfo{
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .framebuffer = framebuffer,
        .renderArea =
            {
                .offset = {0, 0},
                .extent = extent,
            },
        .clearValueCount = 1,
        .pClearValues = &mClearColor,
    };

    command_pool()->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

    command_pool()->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                  vshader->mPipeline);

    VkViewport viewport{
        .x = 0,
        .y = 0,
        .width = (float)img->width(),
        .height = (float)img->height(),
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    command_pool()->set_viewport(0, 1, &viewport);

    VkRect2D scissor{
        .offset = {0, 0},
        .extent = extent,
    };

    command_pool()->set_scissor(0, 1, &scissor);

    command_pool()->framebuffers.push_back(framebuffer);
  }
};

void VulkanRenderer::end_tex_render_pass() {
  vkDeviceWaitIdle(mSetup->logical_device());

  if (mShader != nullptr) {
    command_pool()->end_render_pass();
  }
};
