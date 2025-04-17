#ifndef __RENDERER_IMAGE
#define __RENDERER_IMAGE

#include "../utils/vk_mem_alloc.h"
#include "ioilib/types.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>

// Wrapper class used for Vulkan Images. Not to be confused with the engine's
// built in Image type.
class VulkanTexture : public Texture {
  VkImage mImage;
  VkImageView mImageView;
  VmaAllocation mAllocation;
  VkExtent3D mImageExtent;
  VkFormat mFormat;

  VmaAllocator *mAllocator;
  VkDevice mDevice;

  int mWidth;
  int mHeight;
  int mMipmaps;

protected:
  VulkanTexture();
  friend class VulkanRenderer;

public:
  VulkanTexture(VmaAllocator *allocator, VkDevice device, int width, int height,
                int mipmaps, VkFormat format);
  ~VulkanTexture();

  int width() override { return mWidth; }
  int height() override { return mHeight; }
  int mipmaps() override { return mMipmaps; }
  PixelFormat format() override { return (PixelFormat)mFormat; }

  void set_filter(TextureFilter filter) override {};
  void set_wrap(TextureWrap wrap) override {};
};

#endif