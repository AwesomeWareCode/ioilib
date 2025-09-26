#include "render_pass.hpp"
#include "../../command_pool/command_pool.hpp"

#include "../../texture/texture.hpp"
#include <vulkan/vulkan_core.h>

RenderPass *RenderPass::create(VulkanRenderer *r, VkFormat format) {
  auto pass = new RenderPass();

  pass->set_renderer(r);

  auto device = pass->renderer()->setup()->logical_device();

  VkAttachmentDescription colorAttachment{
      .format = format,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .loadOp =
          VK_ATTACHMENT_LOAD_OP_DONT_CARE,     // we don't really care about the
                                               // state of the previous load op.
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE, // we want the rendered contents
                                               // to be readable later.

      .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE,

      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
      .finalLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

  // We only want to do one subpass, post-processing shit is done by the shader.
  VkAttachmentReference colorAttachmentRef{
      .attachment = 0,
      .layout = VK_IMAGE_LAYOUT_GENERAL,
  };

  VkSubpassDescription subpass{
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachmentRef,
  };

  VkSubpassDependency dependency{};
  dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
  dependency.dstSubpass = 0;
  dependency.srcStageMask =
      VK_PIPELINE_STAGE_HOST_BIT & VK_PIPELINE_STAGE_TRANSFER_BIT;
  dependency.srcAccessMask = 0;
  dependency.dstStageMask =
      VK_PIPELINE_STAGE_HOST_BIT & VK_PIPELINE_STAGE_TRANSFER_BIT;
  dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
  dependency.dependencyFlags = 0;

  VkRenderPassCreateInfo renderPassInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
      .attachmentCount = 1,
      .pAttachments = &colorAttachment,
      .subpassCount = 1,
      .pSubpasses = &subpass,
      .dependencyCount = 1,
      .pDependencies = &dependency,
  };

  VK_CMD(
      vkCreateRenderPass(device, &renderPassInfo, nullptr, &pass->mRenderPass));

  return pass;
}

RenderPass::~RenderPass() {
  auto device = this->renderer()->setup()->logical_device();
  vkDestroyRenderPass(device, mRenderPass, nullptr);
}
