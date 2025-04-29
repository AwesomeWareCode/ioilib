#include "render_pass.hpp"
#include "../swapchain/swapchain.hpp"
#include <vulkan/vulkan_core.h>

RenderPass *RenderPass::create(std::shared_ptr<VulkanRenderer> r) {
  auto pass = new RenderPass();

  pass->set_renderer(r);

  auto device = pass->renderer()->setup()->logical_device();

  VkAttachmentDescription colorAttachment{
      .format = r->swapchain()->format(),
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .loadOp =
          VK_ATTACHMENT_LOAD_OP_DONT_CARE,     // we don't really care about the
                                               // state of the previous load op.
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE, // we want the rendered contents
                                               // to be readable later.

      .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
      .stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE,

      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
      .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
  };

  // We only want to do one subpass, post-processing shit is done by the shader.
  VkAttachmentReference colorAttachmentRef{
      .attachment = 0,
      .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
  };

  VkSubpassDescription subpass{
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachmentRef,
  };

  VkRenderPassCreateInfo renderPassInfo{
      .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
      .attachmentCount = 1,
      .pAttachments = &colorAttachment,
      .subpassCount = 1,
      .pSubpasses = &subpass,
  };

  if (vkCreateRenderPass(device, &renderPassInfo, nullptr,
                         &pass->mRenderPass) != VK_SUCCESS) {
    throw std::runtime_error("failed to create render pass!");
  }

  return pass;
}

RenderPass::~RenderPass() {
  auto device = this->renderer()->setup()->logical_device();
  vkDestroyRenderPass(device, mRenderPass, nullptr);
}