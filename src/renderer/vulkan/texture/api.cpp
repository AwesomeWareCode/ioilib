#include "../renderer/renderer.hpp"
#include "texture.hpp"
#include <vulkan/vulkan_core.h>

void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  // streets say i'm a psychopath for considering this readable.
  // the reality is...they wouldn't understand...

  auto vtex = reinterpret_cast<VulkanTexture *>(texture);
  auto cmd = cur_frame().mCommandBuffer;

  vk_image_transition(cmd, vtex->mImage, VK_IMAGE_LAYOUT_GENERAL,
                      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  VkImageBlit2 blitRegion{
      .sType = VK_STRUCTURE_TYPE_IMAGE_BLIT_2,
      .pNext = nullptr,
      .srcSubresource = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                         .mipLevel = 0,
                         .baseArrayLayer = 0,
                         .layerCount = 1},
      .srcOffsets = {{(int)(source.width + source.x),
                      (int)(source.height + source.y), 0},
                     {(int)source.x, (int)source.y, 0}},
      .dstSubresource = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                         .mipLevel = 0,
                         .baseArrayLayer = 0,
                         .layerCount = 1},
      .dstOffsets = {
          {(int)(dest.width + dest.x), (int)(dest.height + dest.y), 0},
          {(int)dest.x, (int)dest.y, 0}}};

  VkBlitImageInfo2 blitInfo{
      .sType = VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2,
      .pNext = nullptr,
      .srcImage = vtex->mImage,
      .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
      .dstImage = mCurrentFramebuffer,
      .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
      .regionCount = 1,
      .pRegions = &blitRegion,
      .filter = VK_FILTER_LINEAR};

  vkCmdBlitImage2(cmd, &blitInfo);
};

Texture &VulkanRenderer::load_texture(std::string fileName) {
  throw std::runtime_error("vulkan renderer doesn't implement load_texture");
};
Texture &VulkanRenderer::load_texture_from_image(Image image) {
  throw std::runtime_error(
      "vulkan renderer doesn't implement load_texture_from_image");
};
RenderTexture &VulkanRenderer::create_render_texture(int width, int height) {
  throw std::runtime_error(
      "vulkan renderer doesn't implement create_render_texture");
};
void VulkanRenderer::update_texture(Texture *texture,
                                    std::vector<uint8_t> data) {
  throw std::runtime_error("vulkan renderer doesn't implement update_texture");
};