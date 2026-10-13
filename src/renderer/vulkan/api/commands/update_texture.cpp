#include "../../command_pool/command_pool.hpp"
#include "../../texture/texture.hpp"
#include "../../vulkan.hpp"
#include "../../vulkan_functions.h"
#include "../vkcmd.hpp"

void VulkanRenderer::update_texture_command_execute(VRC cmd) {
  auto vtex = reinterpret_cast<VulkanTexture *>(cmd.variant.c.texture);
  VkBufferImageCopy region{};
  region.bufferOffset = 0;
  region.bufferRowLength = 0;
  region.bufferImageHeight = 0;

  region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
  region.imageSubresource.mipLevel = 0;
  region.imageSubresource.baseArrayLayer = 0;
  region.imageSubresource.layerCount = 1;

  region.imageOffset = {0, 0, 0};
  region.imageExtent = {(uint32_t)vtex->width(), (uint32_t)vtex->height(), 1};

  // textures live in GENERAL (that's what their descriptors say). the
  // transitions before and after also order the copy against draws.
  command_pool()->transition_image_vtex(vtex, VK_IMAGE_LAYOUT_GENERAL);

  vkCmdCopyBufferToImage(command_pool()->buffer(), vtex->mBuffer->buffer,
                         vtex->mImage, vtex->cur_layout(), 1, &region);

  command_pool()->transition_image_vtex(vtex, VK_IMAGE_LAYOUT_GENERAL);
}
