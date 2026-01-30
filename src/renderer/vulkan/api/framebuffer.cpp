#include "../command_pool/command_pool.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

void VulkanRenderer::draw_framebuffer_as_blit() {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(this->mSelTex);

  this->command_pool()->transition_image_vtex(
      vtexture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  this->command_pool()->transition_image_swapchain(
      this->mCurrentSwapchainImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  auto destWidth = (int32_t)this->mSwapchain->width();
  auto destHeight = (int32_t)this->mSwapchain->height();

  VkImageBlit blitRegion{
      .srcSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .srcOffsets = {{
                         destWidth,
                         destHeight,
                         0,
                     },
                     {0, 0, 1}},
      .dstSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .dstOffsets = {{
                         destWidth,
                         destHeight,
                         0,
                     },
                     {0, 0, 1}},
  };
  vkCmdBlitImage(this->command_pool()->buffer(), vtexture->mImage,
                 vtexture->cur_layout(), this->mCurrentSwapchainImage->image,
                 this->mCurrentSwapchainImage->cur_layout(), 1, &blitRegion,
                 VK_FILTER_NEAREST);

  this->command_pool()->untransition_image_vtex(vtexture);
  this->command_pool()->transition_image_swapchain(
      this->mCurrentSwapchainImage, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
};
