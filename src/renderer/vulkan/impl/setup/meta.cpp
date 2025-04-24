#include "../../vulkan.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) {
  this->mWindow = win;

  this->choose_physical_device();

  this->setup_logical_device();
}

VulkanRenderer::~VulkanRenderer() { vkDestroyDevice(mLogicalDevice, nullptr); }
