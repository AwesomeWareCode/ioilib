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

  if (this->mKnownWidth != winWidth || this->mKnownHeight != winHeight) {
    this->mKnownWidth = winWidth;
    this->mKnownHeight = winHeight;
    this->resize();
  }

  mCommandPool->set_current(mFrameNumber);

  VK_CMD(vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                         UINT64_MAX));

  VK_CMD(vkResetFences(device, 1, &mInFlightFences[mFrameNumber]));

  VkResult res = vkAcquireNextImageKHR(
      device, mSwapchain->swapchain(), (18446744073709551615UL),
      mImageAvaliableSemaphores[mFrameNumber], nullptr, &mImageIndex);
  switch (res) {
  case VK_SUCCESS:
  case VK_TIMEOUT:
  case VK_NOT_READY:
    // these are success codes
    break;
  case VK_SUBOPTIMAL_KHR:
  case VK_ERROR_OUT_OF_DATE_KHR:
    // this is thrown when we have to resize
    this->mKnownWidth = winWidth;
    this->mKnownHeight = winHeight;
    break;
  default:
#ifndef __MINGW32__
    panic("Error acquiring next image: {}", string_VkResult(res));
#else
    panic("Error acquiring next image: {}", res);
#endif
  }

  mCommandPool->reset_command_buffer();
  mCommandPool->begin_command_buffer(&COMMON_COMMAND_BUFFER_BEGIN_INFO,
                                     mImageIndex);

  this->begin_texture_render(mFrametextures.at(mImageIndex));

  mCommandPool->transition_image(
      reinterpret_cast<VulkanTexture *>(mSelTex)->mImage,
      VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);
};

void VulkanRenderer::set_shader(Shader *shader) {
  this->mShader = shader;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);
  VkExtent2D extent = this->mSwapchain->extent();
  auto images = this->swapchain()->images();

  // Recreate the framebuffers.
  auto device = mSetup->logical_device();
  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (mFramebuffers[i] != NULL) {
      vkDestroyFramebuffer(device, mFramebuffers[i], nullptr);
    }

    auto img = images[i];
    if (!img) {
      continue;
    }
    VkImageView attachments[] = {img->mImageView};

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

  for (auto tex : mDrawnTextures) {
    auto vtex = reinterpret_cast<VulkanTexture *>(tex);

    if (vtex->mShader != nullptr) {
      start_tex_render_pass(tex, mSelTex);
      vtex->draw_quads();
      vtex->reset_quads();
      end_tex_render_pass();
    }
    vtex->mBufferIndex = 0;
  }
  mDrawnTextures.erase(mDrawnTextures.begin(), mDrawnTextures.end());

  mDrawFunc(this);
  this->end_texture_render();

  auto dstImage = mSwapchain->images()[mImageIndex];

  mCommandPool->transition_image(dstImage->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
  // the swapchain image's layout has been defined, therefore it is ready to
  // be rendered to
  dstImage->mReady = true;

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

  VK_CMD(vkQueueSubmit(mSetup->graphics_queue(), 1, &submitInfo,
                       mInFlightFences[mFrameNumber]));

  for (auto framebuffer : mFramebufferTrash) {
    vkDestroyFramebuffer(mSetup->logical_device(), framebuffer, nullptr);
  }
  mFramebufferTrash.erase(mFramebufferTrash.begin(), mFramebufferTrash.end());

  VkPresentInfoKHR presentInfo{};
  presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

  presentInfo.waitSemaphoreCount = 1;
  presentInfo.pWaitSemaphores = signalSemaphores;

  VkSwapchainKHR swapChains[] = {mSwapchain->swapchain()};
  presentInfo.swapchainCount = 1;
  presentInfo.pSwapchains = swapChains;
  presentInfo.pImageIndices = &mImageIndex;

  presentInfo.pResults = nullptr; // Optional

  auto res = vkQueuePresentKHR(mSetup->present_queue(), &presentInfo);
  switch (res) {
  case VK_SUCCESS:
  case VK_SUBOPTIMAL_KHR:
    // these are success codes
    break;
  case VK_ERROR_OUT_OF_DATE_KHR:
    // we can safely ignore this one.
    break;
  default:
// thanks mingw
#ifndef __MINGW32__
    panic("Error presenting queue: {}", string_VkResult(res));
#else
    panic("Error presenting queue: {}", res);
#endif
  }

  auto now = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> diff = now - mFrameTimer;

  while (diff.count() <= mMaxTime) {
    now = std::chrono::high_resolution_clock::now();
    diff = now - mFrameTimer;
  }

  this->mFPS = roundf((1.0 / diff.count()) * 10.0) / 10.0;

  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  mFrameNumber += 1;
  if (mFrameNumber >= MAX_FRAMES_IN_FLIGHT) {
    mFrameNumber = 0;
  }
};

void VulkanRenderer::clear_background(Color color) {
  mCommands.push_back(
      VRC::clear_background_cmd(mSelTex, VRCT::ClearBackground(color)));
};

void VulkanRenderer::draw_texture_opt(TextureOptions *options) {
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

  self->mSelTex->copy_texture(self->mSwapchain->images()[self->mImageIndex],
                              Vec2(0, 0), Vec2(0, 0));

  auto selTex = reinterpret_cast<VulkanTexture *>(self->mSelTex);
  auto selTexShader = reinterpret_cast<VulkanShader *>(selTex->mShader);

  VkRenderPassBeginInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
      .renderPass = vshader->mRenderPass->inner(),
      .framebuffer = self->mFramebuffers[self->mImageIndex],
      .renderArea =
          {
              .offset = {0, 0},
              .extent = swapExtent,
          },

      .clearValueCount = 0,
  };
  auto command_pool = self->mCommandPool;

  command_pool->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

  command_pool->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                              vshader->mPipeline);

  VkViewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = (float)swapExtent.width,
      .height = (float)swapExtent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  command_pool->set_viewport(0, 1, &viewport);

  VkRect2D scissor{
      .offset = {0, 0},
      .extent = swapExtent,
  };

  command_pool->set_scissor(0, 1, &scissor);

  auto buffer = vshader->vertex_buffer();
  VkBuffer indexBuffer = buffer->indexBuffer->buffer;
  VkDeviceSize offsets[] = {0};

  command_pool->bind_vertex_buffers(0, 1, &buffer->vertexBuffer->buffer,
                                    offsets);
  command_pool->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

  if (self->mImageIndex < vshader->mDescSets.size()) {
    command_pool->bind_descriptor_sets(
        VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipelineLayout, 0, 1,
        &vshader->mDescSets.at(self->mImageIndex), 0, nullptr);

    command_pool->draw_indexed(6, 1, 0, 0, 0);
  }

  command_pool->end_render_pass();
};

void VulkanRenderer::draw_framebuffer_as_blit(VulkanRenderer *self) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(self->mSelTex);
  auto destImage = self->mSwapchain->images()[self->mImageIndex];
  auto command_pool = self->mCommandPool;

  command_pool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  command_pool->transition_image(destImage->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  VkImageBlit blitRegion{
      .srcSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .srcOffsets = {{
                         self->mKnownWidth,
                         self->mKnownHeight,
                         0,
                     },
                     {
                         0,
                         0,
                         1,
                     }},
      .dstSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .dstOffsets = {{
                         self->mKnownWidth,
                         self->mKnownHeight,
                         0,
                     },
                     {
                         0,
                         0,
                         1,
                     }},
  };
  command_pool->blit_image(
      vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, destImage->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);
  command_pool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
  command_pool->transition_image(destImage->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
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

      this->mCommandPool->clear_color_image(destImage->mImage,
                                            VK_IMAGE_LAYOUT_GENERAL,
                                            &clearValue, 1, &clearRange);
      break;
    }
    case VRC::Type::DrawTexture: {
      auto texture = cmd.variant.b.opts->texture;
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
        vtexture->push_quads(cmd.variant.b.opts, destImage);
      }

      if (texture != curTexture) {
        mDrawnTextures.push_back(texture);
        curTexture = texture;
      }

      if (cmd.variant.b.opts->mTemporary) {
        delete cmd.variant.b.opts;
      }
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

    mFramebufferTrash.push_back(nullptr);

    if (vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                            &mFramebufferTrash.back()) != VK_SUCCESS) {
      panic("failed to create framebuffer!");
    }

// We don't care about this for release mode, but for debug mode we want the
// "extent out of bounds" errors to begone so we can see the stuff the
// matters.
#ifdef IOILIB_DEBUG
    if (extent.width > img->width()) {
      extent.width = img->width();
    }
    if (extent.height > img->height()) {
      extent.height = img->height();
    }
#endif

    VkRenderPassBeginInfo renderInfo{
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .framebuffer = mFramebufferTrash.back(),
        .renderArea =
            {
                .offset = {0, 0},
                .extent = extent,
            },
        .clearValueCount = 0,
    };

    mCommandPool->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

    mCommandPool->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                vshader->mPipeline);

    VkViewport viewport{
        .x = 0,
        .y = 0,
        .width = (float)img->width(),
        .height = (float)img->height(),
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    mCommandPool->set_viewport(0, 1, &viewport);

    VkRect2D scissor{
        .offset = {0, 0},
        .extent = extent,
    };

    mCommandPool->set_scissor(0, 1, &scissor);
  }
};

void VulkanRenderer::end_tex_render_pass() {
  if (mShader != nullptr) {
    mCommandPool->end_render_pass();
  }
};
