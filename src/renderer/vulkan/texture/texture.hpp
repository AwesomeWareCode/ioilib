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
  std::shared_ptr<VulkanRenderer> mRenderer = nullptr;

  PixelFormat mFormat = PixelFormat::R8G8B8A8_SRGB;
  TextureFilter mFilter = TextureFilter::Linear;
  TextureWrap mWrap = TextureWrap::Repeat;

  Vec2 mGeometry;

  VulkanTexture(std::shared_ptr<VulkanRenderer> renderer, VkImage img,
                Vec2 geometry, VkFormat);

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

class Swapchain : public HasVulkanRenderer {
  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain;
  std::vector<VulkanTexture *> mImages;
  // std::vector<VkImage> mImages;

protected:
  Swapchain() {};

public:
  static Swapchain *create(std::shared_ptr<VulkanRenderer>);
  ~Swapchain();

  VkFormat format() { return mFormat.format; };
  VkColorSpaceKHR color_space() { return mFormat.colorSpace; }
  VkPresentModeKHR mode() { return mMode; }
  VkExtent2D extent() { return mSwapExtent; }
  VkSwapchainKHR swapchain() { return mSwapchain; }

  const std::vector<VulkanTexture *> *images() { return &mImages; }
  std::vector<VulkanTexture *> *images_mut() { return &mImages; }
};
