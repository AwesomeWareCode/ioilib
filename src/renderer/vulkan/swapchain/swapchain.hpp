#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef VSWAPCHAIN_HPP
#define VSWAPCHAIN_HPP

class VSwapchain {
public:
  VulkanRenderer *mRenderer;

  VSwapchain(VulkanRenderer *renderer);
};

#endif