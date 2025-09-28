#include "../../../platform/shared/window.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

std::vector<GPUInfo> WindowWithVulkan::get_gpus() {
  auto inst = vk_instance();

  uint32_t deviceCount = 0;
  VK_CMD(vkEnumeratePhysicalDevices(inst, &deviceCount, nullptr));

  if (deviceCount == 0) {
    panic("No Vulkan devices found\n");
  }
  // println("Found {} Vulkan devices", deviceCount);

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

size_t VulkanRenderer::gpu_num() { return mSetup->physical_device_num(); };
