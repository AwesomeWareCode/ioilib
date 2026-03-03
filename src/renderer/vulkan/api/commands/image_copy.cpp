#include "../../command_pool/command_pool.hpp"
#include "../../texture/texture.hpp"
#include "../../vulkan.hpp"
#include "../../vulkan_functions.h"

void VulkanRenderer::image_copy_command_execute() {
  for (auto cmd : mTextureCopyCommands) {
    auto srcTexture = reinterpret_cast<VulkanTexture *>(cmd.srcTexture);
    auto destTexture = reinterpret_cast<VulkanTexture *>(cmd.destTexture);
    auto source = cmd.source;
    auto dest = cmd.dest;

    if (srcTexture->cur_layout() == VK_IMAGE_LAYOUT_UNDEFINED) {
      command_pool()->transition_image_vtex(srcTexture,
                                            VK_IMAGE_LAYOUT_GENERAL);
    }
    if (destTexture->cur_layout() == VK_IMAGE_LAYOUT_UNDEFINED) {
      command_pool()->transition_image_vtex(destTexture,
                                            VK_IMAGE_LAYOUT_GENERAL);
    }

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

    vkCmdCopyImage(command_pool()->buffer(), srcTexture->mImage,
                   srcTexture->cur_layout(), destTexture->mImage,
                   destTexture->cur_layout(), 1, &blitRegion);
  }

  mTextureCopyCommands.erase(mTextureCopyCommands.begin(),
                             mTextureCopyCommands.end());
}
