#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

void VulkanRenderer::start_tex_render_pass(Texture *destTex) {
  auto extent = swapchain()->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  if (vshader != nullptr) [[likely]] {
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
      mRenderPassFramebuffer = nullptr;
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

    this->mInTexRenderPass = true;
  }
};

void VulkanRenderer::end_tex_render_pass() {

  if (mShader != nullptr) [[likely]] {
    vkCmdEndRenderPass(command_pool()->buffer());
    this->mInTexRenderPass = false;
  }
};

void VulkanRenderer::set_shader_pipeline(Shader *shader) {
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

  if (vshader != nullptr) [[likely]] {
    vkCmdBindPipeline(command_pool()->buffer(), VK_PIPELINE_BIND_POINT_GRAPHICS,
                      vshader->mPipeline);
  }
}
