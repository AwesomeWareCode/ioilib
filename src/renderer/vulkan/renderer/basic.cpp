/**
    Functions that pertain to performing basic tasks on the renderer, such as
   clearing the background.
*/

#include "renderer.hpp"
#include <cstdint>
#include <vector>

void VulkanRenderer::clear_background(Color color) {
  VkClearColorValue clearValue = {
      (float)color.r / 255.0f,
      (float)color.g / 255.0f,
      (float)color.b / 255.0f,
      (float)color.a / 255.0f,
  };

  VkImageSubresourceRange clearRange = (VkImageSubresourceRange){
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = VK_REMAINING_MIP_LEVELS,
      .baseArrayLayer = 0,
      .layerCount = VK_REMAINING_ARRAY_LAYERS,
  };

  auto cmd = cur_frame().mCommandBuffer;

  vkCmdClearColorImage(cmd, mFrameBuffer->mImage, VK_IMAGE_LAYOUT_GENERAL,
                       &clearValue, 1, &clearRange);
}

void VulkanRenderer::begin_texture_render(RenderTexture &target) {
  throw std::runtime_error(
      "vulkan renderer doesn't implement begin_texture_render");
};
void VulkanRenderer::end_texture_render() {
  throw std::runtime_error(
      "vulkan renderer doesn't implement end_texture_render");
};

void VulkanRenderer::draw_text(std::string text, int posX, int posY,
                               int fontSize, Color color) {
  throw std::runtime_error("vulkan renderer doesn't implement draw_text");
};
int VulkanRenderer::measure_text(std::string text, int fontSize) {
  throw std::runtime_error("vulkan renderer doesn't implement measure_text");
};
