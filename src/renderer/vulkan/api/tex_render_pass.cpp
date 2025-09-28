#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"

void VulkanRenderer::start_tex_render_pass(Texture *destTex) {
  auto extent = swapchain()->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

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
  if (mShader != nullptr) {
    command_pool()->end_render_pass();
  }
};

void VulkanRenderer::set_shader_pipeline(Shader *shader) {
  auto vshader = reinterpret_cast<VulkanShader *>(shader);
  command_pool()->bind_pipeline(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                vshader->mPipeline);
}
