#include "vsetup.hpp"
#include "../vulkan_functions.h"
#include <cstdlib>

VSetup *VSetup::create(VulkanRenderer *renderer, size_t idx, bool *avail) {
  VSetup *th = new VSetup();

  th->set_renderer(renderer);

  th->mPhysicalDevices = std::vector<VkPhysicalDevice>();

  th->choose_physical_device(idx, renderer->window(), avail);
  if (!*avail) {
    // VSetup isn't fully set up yet, making it unsafe to delete, so we just
    // have to live with the memory leak.
    return NULL;
  }
  th->setup_logical_device();

  return th;
}

VSetup::~VSetup() { vkDestroyDevice(mLogicalDevice, nullptr); }
