#include "texture.hpp"
#include "../renderer/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

VulkanTexture::VulkanTexture(VmaAllocator *allocator, VkDevice device,
                             int width, int height, int mipmaps,
                             VkFormat format) {

  this->mFormat = format;
  this->mImageExtent = {
      (uint32_t)width,
      (uint32_t)height,
      1,
  };
  this->mAllocator = allocator;
  this->mDevice = device;

  VkImageUsageFlags drawImageUsages{};
  drawImageUsages |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
  drawImageUsages |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
  drawImageUsages |= VK_IMAGE_USAGE_STORAGE_BIT;
  drawImageUsages |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

  VkImageCreateInfo createInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .pNext = nullptr,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = format,
      .extent = this->mImageExtent,
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT, // for MSAA. we will not be using it by
                                        // default, so default it to 1 sample
                                        // per pixel.
      .tiling =
          VK_IMAGE_TILING_OPTIMAL, // optimal tiling, which means the image is
                                   // stored on the best gpu format

      .usage = drawImageUsages,
  };

  VmaAllocationCreateInfo rimgAllocInfo = {
      .usage = VMA_MEMORY_USAGE_GPU_ONLY,
      .requiredFlags =
          VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT),
  };

  vmaCreateImage(*mAllocator, &createInfo, &rimgAllocInfo, &mImage,
                 &mAllocation, nullptr);

  VkImageViewCreateInfo viewCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .pNext = nullptr,
      .image = mImage,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = format,
      .subresourceRange =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
  };

  vkCreateImageView(mDevice, &viewCreateInfo, nullptr, &this->mImageView);
}

VulkanTexture::~VulkanTexture() {
  vkDestroyImageView(mDevice, mImageView, nullptr);

  vmaDestroyImage(*mAllocator, mImage, nullptr);
}

VulkanTexture::VulkanTexture() {}
