#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

#pragma once

class VulkanTexture : public Texture {
private:
  VkImage mImage = nullptr;
  VkImageView mImageView = nullptr;

  VmaAllocation mAllocation = nullptr;
  VkSampler mSampler = nullptr;

  // VulkanTextures are performance sensitive due to load_texture_blank needing
  // to be called up to 10 times when we resize a window. The result is that,
  // while we'd normally use shared_ptr here, we're playing it loose in order to
  // skip the massive steps it takes for C++ to make one
  VulkanRenderer &mRenderer;

  PixelFormat mFormat = PixelFormat::R8G8B8A8_SRGB;
  TextureFilter mFilter = TextureFilter::Linear;
  TextureWrap mWrap = TextureWrap::Repeat;

  Vec2 mGeometry;

  VulkanTexture(VulkanRenderer &renderer, VkImage img, Vec2 geometry, VkFormat);

  friend class Swapchain;

public:
  int width() override;
  int height() override;

  PixelFormat format() override;
  void set_filter(TextureFilter filter) override;
  void set_wrap(TextureWrap wrap) override;
  ~VulkanTexture();

  friend class VulkanRenderer;
  friend class VulkanShader;
};

class Swapchain {
  // Swapchains use a reference instead of a shared_ptr because it needs to use
  // a reference when creating VulkanTextures.
  VulkanRenderer &mRenderer;

  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain;
  std::vector<VulkanTexture *> mImages;

protected:
  Swapchain(VulkanRenderer &renderer) : mRenderer(renderer) {};

public:
  static Swapchain *create(VulkanRenderer &);
  ~Swapchain();

  VkFormat format() { return mFormat.format; };
  VkColorSpaceKHR color_space() { return mFormat.colorSpace; }
  VkPresentModeKHR mode() { return mMode; }
  VkExtent2D extent() { return mSwapExtent; }
  VkSwapchainKHR swapchain() { return mSwapchain; }

  const std::vector<VulkanTexture *> *images() { return &mImages; }
  std::vector<VulkanTexture *> *images_mut() { return &mImages; }
};
