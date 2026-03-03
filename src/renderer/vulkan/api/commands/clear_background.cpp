#include "../../command_pool/command_pool.hpp"
#include "../../texture/texture.hpp"
#include "../../vulkan.hpp"
#include "../../vulkan_functions.h"

void VulkanRenderer::clear_command_execute(VRC cmd) {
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

  vkCmdClearColorImage(command_pool()->buffer(), destImage->mImage,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clearValue, 1,
                       &clearRange);
}
