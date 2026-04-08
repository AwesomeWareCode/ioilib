#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include "../vulkan_functions.h"
#include <ioilib/utils/panic.hpp>

void VulkanRenderer::start_tex_render_pass(Texture *destTex) {
  auto extent = swapchain()->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  if (vshader != nullptr) [[likely]] {
    if (mPFNvkCmdBeginRenderingKHR) [[likely]] {
      auto command_pool = this->command_pool();
      auto command_pool_buffer = command_pool->buffer();

      auto vtex = reinterpret_cast<VulkanTexture *>(destTex);

      command_pool->transition_image_vtex(vtex,
                                          VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

      VkRenderingAttachmentInfoKHR rendAttachInfo{
          .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
          .pNext = nullptr,
          .imageView = vtex->image_view(),
          .imageLayout = vtex->cur_layout(),
          .resolveMode = VK_RESOLVE_MODE_NONE,
          .resolveImageView = VK_NULL_HANDLE,
          .resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED,
          .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
          .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
          .clearValue = mClearColor,
      };

      auto extent =
          VkExtent2D{(uint32_t)vtex->width(), (uint32_t)vtex->height()};

      VkRenderingInfo rendInfo{
          .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
          .pNext = NULL,
          .flags = 0,
          .renderArea =
              {
                  .offset = VkOffset2D{0, 0},
                  .extent = extent,
              },
          .layerCount = 1,
          .viewMask = 0,
          .colorAttachmentCount = 1,
          .pColorAttachments = &rendAttachInfo,
          .pDepthAttachment = 0,
          .pStencilAttachment = 0,
      };

      mPFNvkCmdBeginRenderingKHR(command_pool_buffer, &rendInfo);

      VkViewport viewport{
          .x = 0,
          .y = 0,
          .width = (float)extent.width,
          .height = (float)extent.height,
          .minDepth = 0.0f,
          .maxDepth = 1.0f,
      };

      vkCmdSetViewport(command_pool_buffer, 0, 1, &viewport);

      VkRect2D scissor{
          .offset = {0, 0},
          .extent = extent,
      };

      vkCmdSetScissor(command_pool_buffer, 0, 1, &scissor);
    } else {
      auto device = setup()->logical_device();

      auto img = reinterpret_cast<VulkanTexture *>(destTex);

      VkImageView attachments[] = {img->mImageView};

      VkFramebufferCreateInfo framebufferInfo{
          .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
          .renderPass = vshader->mRenderPass,
          .attachmentCount = 1,
          .pAttachments = attachments,
          .width = (uint32_t)img->width(),
          .height = (uint32_t)img->height(),
          .layers = 1,
      };

      if (mRenderPassFramebuffer) {
        vkDestroyFramebuffer(device, mRenderPassFramebuffer, nullptr);
        mRenderPassFramebuffer = VK_NULL_HANDLE;
      }
      VK_CMD(vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                                 &mRenderPassFramebuffer));

      if (extent.width > img->width()) {
        extent.width = img->width();
      }
      if (extent.height > img->height()) {
        extent.height = img->height();
      }

      VkRenderPassBeginInfo renderInfo{
          .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
          .renderPass = vshader->mRenderPass,
          .framebuffer = mRenderPassFramebuffer,
          .renderArea =
              {
                  .offset = {0, 0},
                  .extent = extent,
              },
          .clearValueCount = 1,
          .pClearValues = &mClearColor,
      };

      vkCmdBeginRenderPass(command_pool()->buffer(), &renderInfo,
                           VK_SUBPASS_CONTENTS_INLINE);

      VkViewport viewport{
          .x = 0,
          .y = 0,
          .width = (float)img->width(),
          .height = (float)img->height(),
          .minDepth = 0.0f,
          .maxDepth = 1.0f,
      };

      vkCmdSetViewport(command_pool()->buffer(), 0, 1, &viewport);

      VkRect2D scissor{
          .offset = {0, 0},
          .extent = extent,
      };

      vkCmdSetScissor(command_pool()->buffer(), 0, 1, &scissor);
    }
  }
};

void VulkanRenderer::end_tex_render_pass() {
  if (mShader != nullptr) [[likely]] {
    if (mPFNvkCmdBeginRenderingKHR) [[likely]] {
      mPFNvkCmdEndRenderingKHR(command_pool()->buffer());
    } else {
      vkCmdEndRenderPass(command_pool()->buffer());
    }
  }
};

void VulkanRenderer::set_shader_pipeline(Shader *shader) {
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

  if (vshader != nullptr) [[likely]] {
    vkCmdBindPipeline(command_pool()->buffer(), VK_PIPELINE_BIND_POINT_GRAPHICS,
                      vshader->mPipeline);
  }
}
