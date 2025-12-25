#include "../../../platform/shared/window.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

std::vector<GPUInfo> WindowWithVulkan::get_gpus() {
  std::vector<GPUInfo> gpus;
  // auto devices = VSetup::physical_devices(vk_instance(), vk_surface(), NULL);

  // for (int i = 0; i < devices.size(); i++) {
  //   auto device = devices[i];
  //   VkPhysicalDeviceProperties props;
  //   vkGetPhysicalDeviceProperties(device, &props);
  //   auto gpu_name = std::string(props.deviceName, props.deviceName + 255);
  //   gpus.push_back(GPUInfo(i, gpu_name));
  // }

  return gpus;
}

size_t VulkanRenderer::gpu_num() { return mSetup->physical_device_num(); };
