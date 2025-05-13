#include "vsetup.hpp"
#include "../memory/memory.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VSetup *VSetup::create(std::shared_ptr<VulkanRenderer> renderer) {
  VSetup *th = new VSetup();

  th->set_renderer(renderer);

  th->mPhysicalDevices = std::vector<VkPhysicalDevice>();

  th->choose_physical_device();
  th->setup_logical_device();

  return th;
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, &gAllocator); }