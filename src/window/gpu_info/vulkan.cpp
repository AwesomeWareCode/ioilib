#include "../../renderer/vulkan/setup/vsetup.hpp"
#include "../internal.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include <cstdlib>
#include <set>
#include <vulkan/vulkan_core.h>

std::vector<GPUInfo> WindowWithVulkan::get_gpus() {
  auto inst = vk_instance();

  uint32_t deviceCount = 0;
  auto res = vkEnumeratePhysicalDevices(inst, &deviceCount, nullptr);
  if (res != VK_SUCCESS) {

    exit(0);
  }

  if (deviceCount == 0) {
    throw new std::runtime_error("No Vulkan devices found\n");
  }
  println("Found {} Vulkan devices", deviceCount);

  auto devices =
      (VkPhysicalDevice *)malloc(sizeof(VkPhysicalDevice) * deviceCount);

  vkEnumeratePhysicalDevices(inst, &deviceCount, devices);

  std::vector<GPUInfo> gpus;

  for (int i = 0; i < deviceCount; i++) {
    auto device = devices[i];
    auto score =
        VSetup::physical_device_suitability(this, vk_surface(), device);
    if (score >= 0) {
      VkPhysicalDeviceProperties props;
      vkGetPhysicalDeviceProperties(device, &props);

      auto gpu_name = std::string(props.deviceName, props.deviceName + 255);

      gpus.push_back(GPUInfo(i, gpu_name));
    }
  }

  free(devices);

  return gpus;
}