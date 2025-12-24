#include "vsetup.hpp"

// temporary bridge for bridging the static C++ functions to Rust code.
// The ultimate goal should be that this file doesn't exist.

extern "C" {
void vsetup_get_physical_devices(VkInstance inst, VkSurfaceKHR surface,
                                 VkPhysicalDevice *devices, size_t *out) {
  auto d = VSetup::physical_devices(inst, surface, NULL);
  *out = d.size();

  if (devices != nullptr) {
      for (auto de : d) {
          printf("%p\n", de);
      }
      //*devices = d.data();
    memcpy(devices, d.data(), d.size() * sizeof(VkPhysicalDevice));
  }
}
QueueFamilies vsetup_get_queue_families(VkSurfaceKHR surface,
                                        VkPhysicalDevice device) {
    printf("> %p\n", device);
  return VSetup::get_queue_families(surface, device);
}
}
