#include "../../command_pool/command_pool.hpp"
#include "../../texture/texture.hpp"
#include "../../vulkan.hpp"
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

  command_pool()->copy_buffer_to_image(vtex->mBuffer->buffer, vtex->mImage,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
                                       &region);
}
