#include "vsetup.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VSetup::VSetup(VulkanRenderer *renderer) {
  assert(this != NULL);
  this->mRenderer = renderer;
  this->mPhysicalDevices = std::vector<VkPhysicalDevice>();

  this->choose_physical_device();
  this->setup_logical_device();
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, nullptr); }
