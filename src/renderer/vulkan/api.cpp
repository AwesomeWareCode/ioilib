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

  VK_CMD(vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                         UINT64_MAX));

  for (auto framebuffer : command_pool()->framebuffers) {
    vkDestroyFramebuffer(mSetup->logical_device(), framebuffer, nullptr);
  }

  // other stuff that needs to be waited on the fence

  command_pool()->framebuffers.erase(command_pool()->framebuffers.begin(),
                                     command_pool()->framebuffers.end());

  VK_CMD(vkResetFences(device, 1, &mInFlightFences[mFrameNumber]));

swapchainGetRetry:
  VkResult res = vkAcquireNextImageKHR(
      device, mSwapchain->swapchain(), UINT64_MAX - 1,
      mImageAvaliableSemaphores[mFrameNumber], nullptr, &mImageIndex);

  switch (res) {
  case VK_SUCCESS:
  case VK_TIMEOUT:
  case VK_NOT_READY:
    // these are success codes
    break;
  case VK_SUBOPTIMAL_KHR:
    this->mKnownWidth = winWidth;
    this->mKnownHeight = winHeight;
    break;
  case VK_ERROR_OUT_OF_DATE_KHR:
    this->mKnownWidth = winWidth;
    this->mKnownHeight = winHeight;
    // this->resize();
    mSwapchain->recreate();
    goto swapchainGetRetry;
    break;
  default:
#ifndef __MINGW32__
    panic("Error acquiring next image: {}", string_VkResult(res));
#else
    panic("Error acquiring next image: {}", res);
#endif
  }

  command_pool()->reset_command_buffer();
  command_pool()->begin_command_buffer(&COMMON_COMMAND_BUFFER_BEGIN_INFO,
                                       mImageIndex);

  this->begin_texture_render(mFrametextures.at(mImageIndex));

  command_pool()->transition_image(
      reinterpret_cast<VulkanTexture *>(mSelTex)->mImage,
      VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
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

  // this->mDrawFunc(this);
  draw_framebuffer_as_blit(this);
  this->end_texture_render();

  auto dstImage = mSwapchain->images()[mImageIndex];

  // the swapchain image's layout has been defined, therefore it is ready to
  // be rendered to
  dstImage->mReady = true;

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

  mFrameNumber = (mFrameNumber + 1) % MAX_FRAMES_IN_FLIGHT;
  // println("image index was: {}", mImageIndex);
  // println("frame number: {}", mFrameNumber);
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

  if (destTexture->mShader != nullptr) {
    Renderer::TextureOptions opts;
    opts.texture = destTexture;

    destTexture->reset_quads();
    destTexture->push_quads(&opts, destTexture);
    destTexture->draw_quads();
  } else {
    println("setting shader");
    destTexture->set_shader(self->default_shader());
  }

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
  auto destImage = self->mSwapchain->images()[self->mImageIndex];

  self->command_pool()->transition_image(vtexture->mImage,
                                         VK_IMAGE_LAYOUT_GENERAL,
                                         VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  self->command_pool()->transition_image(destImage->mImage,
                                         VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  auto destWidth = self->mKnownWidth;
  auto destHeight = self->mKnownHeight;
  if (destWidth >= destImage->width()) {
    destWidth = destImage->width();
  }
  if (destHeight >= destImage->height()) {
    destHeight = destImage->height();
  }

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
      vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, destImage->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);
  self->command_pool()->transition_image(vtexture->mImage,
                                         VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                         VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
  self->command_pool()->transition_image(destImage->mImage,
                                         VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                         VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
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

      command_pool()->transition_image(destImage->mImage,
                                       VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

      command_pool()->clear_color_image(destImage->mImage,
                                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                        &clearValue, 1, &clearRange);

      command_pool()->transition_image(destImage->mImage,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                       VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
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
        .pClearValues = &this->mClearColor,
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
