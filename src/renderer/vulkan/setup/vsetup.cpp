#include "vsetup.hpp"
#include "../vulkan_functions.h"
#include <cstdlib>

VSetup *VSetup::create(VulkanRenderer *renderer, size_t idx) {
  VSetup *th = new VSetup();

  th->set_renderer(renderer);

  th->mPhysicalDevices = std::vector<VkPhysicalDevice>();

  th->choose_physical_device(idx, renderer->window());
  th->setup_logical_device();

  return th;
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, nullptr); }
