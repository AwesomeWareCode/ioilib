#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef VSWAPCHAIN_HPP
#define VSWAPCHAIN_HPP

class VSwapchain {

  class SwapchainSupport {
    VkSurfaceCapabilitiesKHR mCapabilities;
    std::vector<VkSurfaceFormatKHR> mFormats;
    std::vector<VkPresentModeKHR> mPresentModes;

  public:
    SwapchainSupport(VkPhysicalDevice device);
  };

  VSwapchain();
};

#endif