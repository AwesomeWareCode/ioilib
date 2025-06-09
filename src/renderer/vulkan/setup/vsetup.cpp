#include "vsetup.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VSetup *VSetup::create(std::shared_ptr<VulkanRenderer> renderer, size_t idx) {
  VSetup *th = new VSetup();

  th->set_renderer(renderer);

  th->mPhysicalDevices = std::vector<VkPhysicalDevice>();

  th->choose_physical_device(idx);
  th->setup_logical_device();

  return th;
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, nullptr); }