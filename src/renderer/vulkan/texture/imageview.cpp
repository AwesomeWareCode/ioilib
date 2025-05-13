#include "../memory/memory.hpp"
#include "../setup/vsetup.hpp"
#include "texture.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>

ImageView *ImageView::create(std::shared_ptr<VulkanRenderer> r, VkImage *img,
                             VkFormat format) {
  ImageView *th = new ImageView();

  th->set_renderer(r);

  VkImageViewCreateInfo createInfo{.sType =
                                       VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                                   .image = *img,
                                   .viewType = VK_IMAGE_VIEW_TYPE_2D,
                                   .format = format,
                                   .components =
                                       {
                                           .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                                           .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                                           .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                                           .a = VK_COMPONENT_SWIZZLE_IDENTITY,
                                       },

                                   .subresourceRange = {
                                       .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                       .baseMipLevel = 0,
                                       .levelCount = 1,
                                       .baseArrayLayer = 0,
                                       .layerCount = 1,
                                   }};

  if (vkCreateImageView(th->renderer()->setup()->logical_device(), &createInfo,
                        &gAllocator, &th->mView) != VK_SUCCESS) {
    panic("failed to create image views!");
  }

  return th;
}

ImageView::~ImageView() {
  vkDestroyImageView(renderer()->setup()->logical_device(), mView, &gAllocator);
}