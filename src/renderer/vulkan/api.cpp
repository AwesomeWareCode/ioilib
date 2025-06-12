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
  auto device = mSetup->logical_device();
  auto swapExtent = mSwapchain->extent();

  auto winWidth = window()->width();
  auto winHeight = window()->height();

  // for wayland with love
  // if (this->mKnownWidth != winWidth || this->mKnownHeight != winHeight) {
  //   this->resize();
  //   this->mKnownWidth = winWidth;
  //   this->mKnownHeight = winHeight;
  // }

  mCommandPool->set_current(mFrameNumber);

  VK_CMD(vkWaitForFences(device, 1, &mInFlightFences[mFrameNumber], VK_TRUE,
                         UINT64_MAX));

  int khr_loop_amount = 0;
khr_acquire:
  VK_CMD(vkResetFences(device, 1, &mInFlightFences[mFrameNumber]));

  VkResult res = vkAcquireNextImageKHR(
      device, mSwapchain->swapchain(), (18446744073709551615UL),
      mImageAvaliableSemaphores[mFrameNumber], nullptr, &mImageIndex);
  switch (res) {
  case VK_SUCCESS:
  case VK_TIMEOUT:
  case VK_NOT_READY:
  case VK_SUBOPTIMAL_KHR:
    // these are success codes
    break;
    // this is thrown when we have to resize
  case VK_ERROR_OUT_OF_DATE_KHR:
    this->resize();
    this->mKnownWidth = winWidth;
    this->mKnownHeight = winHeight;
    // we want to put an upper limit on the amount times we can resize, 10 at
    // most
    khr_loop_amount += 1;
    if (khr_loop_amount <= 10) {
      goto khr_acquire;
    } else {
      panic("VK_ERROR_OUT_OF_DATE_KHR thrown 10 times. Resizing is a lost "
            "cause.");
    }
    break;
  default:
    panic("Error acquiring next image: {}", string_VkResult(res));
  }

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
  auto images = this->swapchain()->images();

  // Recreate the framebuffers.
  auto device = mSetup->logical_device();
  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    auto framebuffer = mFramebuffers.at(i);

    vkDestroyFramebuffer(device, framebuffer, nullptr);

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

  // // destroy the framebuffers.
  // auto device = mSetup->logical_device();
  // for (int i = 0; i < mFramebuffers.size(); i++) {
  //   auto framebuffer = mFramebuffers.at(i);

  //   vkDestroyFramebuffer(device, framebuffer, nullptr);
  // }
}

void VulkanRenderer::end_rendering() {
  execute_commands();

  // either draw the framebuffer as a quad, or by blitting, based on whether a
  // shader is set
  mDrawFunc(this);

  auto dstImage = mSwapchain->images()[mImageIndex];
  mCommandPool->transition_image(dstImage->mImage, VK_IMAGE_LAYOUT_GENERAL,
                                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
  // the swapchain image's layout has been defined, therefore it is ready to be
  // rendered to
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
    panic("Error presenting queue: {}", string_VkResult(res));
  }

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
  mCommands.push_back(VRC::clear_background_cmd(VRCT::ClearBackground(color)));
};

void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  mCommands.push_back(VRC::draw_texture_cmd(
      VRCT::DrawTexture(texture, source, dest, origin, rotation, tint)));
};

void VulkanRenderer::draw_framebuffer_as_quad(VulkanRenderer *self) {
  auto swapExtent = self->mSwapchain->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(self->mShader);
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
  auto vertBuffer = buffer->vertex_buffer();
  auto indBuffer = buffer->indice_buffer();
  VkBuffer vertexBuffers[] = {vertBuffer->mBuffer};
  VkDeviceSize offsets[] = {0};
  VkBuffer indexBuffer = indBuffer->mBuffer;

  command_pool->bind_vertex_buffers(0, 1, vertexBuffers, offsets);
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
  command_pool->transition_image(destImage->mImage, VK_IMAGE_LAYOUT_GENERAL,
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
      }},
  };
  command_pool->blit_image(
      vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, destImage->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);
  command_pool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_GENERAL,
                                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
  command_pool->transition_image(destImage->mImage,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                 VK_IMAGE_LAYOUT_GENERAL);
};

void VulkanRenderer::execute_commands() {
  auto swapExtent = mSwapchain->extent();
  auto destImage = reinterpret_cast<VulkanTexture *>(mSelTex);

  Shader *curTexShader = nullptr;

  // Something, somewhere ,somehow...resets the layout of all our textures.
  // *Every* time we get to this function. Doesn't matter where we set it.
  // So before we execute any commands, we have to set the layout of all of them
  // to general.
  for (auto tex : mLoadedTextures) {
    mCommandPool->transition_image(
        reinterpret_cast<VulkanTexture *>(tex)->mImage,
        VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);
  }

  for (VRC cmd : mCommands) {
    switch (cmd.type) {
      // there are two ways we can clear the background.
      // either when the render pass for the main framebuffer starts, or right
      // here, manually.
      // Some GPUs like it better when we do the former (and
      // will outright ignore attempts to do the latter).
      // Others don't mind, but then if we only do the former, X11 specifically
      // seems to not like it...? I type that out knowing I have the actual
      // issue wrong, but it just goes to show that, for minimal bug reports,
      // we should just do both.
    case VRC::Type::ClearBackground: {
      Color color = cmd.variant.a.color;
      mClearColor = {
          (float)color.r / 255.0f,
          (float)color.g / 255.0f,
          (float)color.b / 255.0f,
          (float)color.a / 255.0f,
      };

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

      this->mCommandPool->clear_color_image(destImage->mImage,
                                            VK_IMAGE_LAYOUT_GENERAL,
                                            &clearValue, 1, &clearRange);
      break;
    }
    case VRC::Type::DrawTexture: {
      auto texture = cmd.variant.b.texture;
      auto source = cmd.variant.b.source;
      auto dest = cmd.variant.b.dest;
      auto origin = cmd.variant.b.origin;
      auto rotation = cmd.variant.b.rotation;
      auto tint = cmd.variant.b.tint;

      VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);

      if (vtexture->mShader != curTexShader) {
        if (curTexShader != nullptr) {
          end_tex_render_pass();
        }
        start_tex_render_pass(vtexture);
        curTexShader = vtexture->mShader;
      }

      vtexture->mDrawFunc(vtexture, destImage, source, dest, origin, rotation,
                          tint);
      break;
    }
    case VRC::Type::DrawText: {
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

void VulkanRenderer::start_tex_render_pass(Texture *tex) {
  auto extent = swapchain()->extent();
  auto vtexture = reinterpret_cast<VulkanTexture *>(tex);
  auto vshader = reinterpret_cast<VulkanShader *>(vtexture->mShader);

  assert(vtexture);
  assert(vshader);

  VkRenderPassBeginInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
      .renderPass = vshader->mRenderPass->inner(),
      .framebuffer = vtexture->mFramebuffers[mImageIndex],
      .renderArea =
          {
              .offset = {0, 0},
              .extent = extent,
          },
      .clearValueCount = 1,
      .pClearValues = &mClearColor,
  };

  mCommandPool->begin_render_pass(&renderInfo, VK_SUBPASS_CONTENTS_INLINE);

  mCommandPool->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                              vshader->mPipeline);

  VkViewport viewport{
      .x = 0,
      .y = 0,
      .width = (float)extent.width,
      .height = (float)extent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  mCommandPool->set_viewport(0, 1, &viewport);

  VkRect2D scissor{
      .offset = {0, 0},
      .extent = extent,
  };

  mCommandPool->set_scissor(0, 1, &scissor);
};
void VulkanRenderer::end_tex_render_pass() { mCommandPool->end_render_pass(); };