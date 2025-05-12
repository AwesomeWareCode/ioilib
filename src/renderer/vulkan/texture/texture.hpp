#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

#pragma once

class VulkanTexture : public Texture {
private:
  VkImage mImage;
  // std::shared_ptr<VulkanRenderer> mRenderer;

public:
  int width() override;
  int height() override;
  int mipmaps() override;
  PixelFormat format() override;
  void set_filter(TextureFilter filter) override;
  void set_wrap(TextureWrap wrap) override;

  friend class VulkanRenderer;
};

class Swapchain : public HasVulkanRenderer {
  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain;
  std::vector<VkImage> mImages;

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

  const std::vector<VkImage> *images() { return &mImages; }
  std::vector<VkImage> *images_mut() { return &mImages; }
};

class ImageView : public HasVulkanRenderer {
  VkImageView mView = nullptr;

protected:
  ImageView() {};

public:
  static ImageView *create(std::shared_ptr<VulkanRenderer> r, VkImage *,
                           VkFormat);
  ~ImageView();

  VkImageView operator*() { return this->mView; }
};
