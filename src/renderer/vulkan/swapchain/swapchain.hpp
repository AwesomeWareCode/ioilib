#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef VSWAPCHAIN_HPP
#define VSWAPCHAIN_HPP

class VSwapchain {
  VulkanRenderer *mRenderer;
  VkSurfaceFormatKHR mFormat;

public:
  VSwapchain(VulkanRenderer *renderer);
};

#endif