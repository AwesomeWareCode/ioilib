#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef Swapchain_HPP
#define Swapchain_HPP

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
  const VkSwapchainKHR *swapchain() { return &mSwapchain; }

  const std::vector<VkImage> *images() { return &mImages; }
  std::vector<VkImage> *images_mut() { return &mImages; }
};

#endif