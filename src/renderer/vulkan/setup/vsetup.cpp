#include "vsetup.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VSetup::VSetup(VulkanRenderer *renderer) {
  this->mRenderer = renderer;

  this->choose_physical_device();

  this->setup_logical_device();
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, nullptr); }
