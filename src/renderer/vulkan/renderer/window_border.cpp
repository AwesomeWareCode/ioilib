#include "renderer.hpp"

void VulkanRenderer::window_border_start_render() {
  mWindowBorderExtent.width = mWindowBorderFrameBuffer->mImageExtent.width;
  mWindowBorderExtent.height = mWindowBorderFrameBuffer->mImageExtent.height;

  this->vk_image_transition(cur_frame().mCommandBuffer,
                            mWindowBorderFrameBuffer->mImage,
                            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_GENERAL);
}
void VulkanRenderer::window_border_render() {

  auto cmd = cur_frame().mCommandBuffer;
  auto swapImage = mSwapchainImages.at(mSwapchainImageIndex);
  VkClearColorValue clearValue = {
      6.f / 255,
      59.f / 255,
      26.f / 255,
      255.f / 255,
  };

  VkImageSubresourceRange clearRange = (VkImageSubresourceRange){
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = VK_REMAINING_MIP_LEVELS,
      .baseArrayLayer = 0,
      .layerCount = VK_REMAINING_ARRAY_LAYERS,
  };

  vkCmdClearColorImage(cmd, mWindowBorderFrameBuffer->mImage,
                       VK_IMAGE_LAYOUT_GENERAL, &clearValue, 1, &clearRange);
}
void VulkanRenderer::window_border_end_render() {
  vk_image_transition(cur_frame().mCommandBuffer,
                      mWindowBorderFrameBuffer->mImage, VK_IMAGE_LAYOUT_GENERAL,
                      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
}