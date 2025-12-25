#include "ioilib/utils/print.hpp"
#include "vsetup.hpp"
#include <array>
#include <cstdint>
#include <cstdlib>
#include <set>
#include <tuple>
#include <vulkan/vulkan_core.h>

extern "C" {
VkPhysicalDevice rs_vsetup_physical_device(struct rs_VSetup *);
size_t rs_vsetup_physical_device_num(struct rs_VSetup *);
void rs_vsetup_get_physical_devices(vkInstanceHolder inst, VkSurfaceKHR surface,
                                    VkPhysicalDevice *devices, size_t *out,
                                    uint32_t *suitableIndex);
QueueFamilies rs_vsetup_get_queue_families(vkInstanceHolder inst,
                                           VkSurfaceKHR surface,
                                           VkPhysicalDevice device);
}

VkPhysicalDevice VSetup::physical_device() {
  return rs_vsetup_physical_device(mRS);
}

size_t VSetup::physical_device_num() {
  return rs_vsetup_physical_device_num(mRS);
};

bool VSetup::physical_device_extension_support(VkPhysicalDevice device) {
  uint32_t extensionCount;
  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              nullptr));

  VkExtensionProperties *exts = (VkExtensionProperties *)malloc(
      extensionCount * sizeof(VkExtensionProperties));

  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              exts));

  std::set<std::string> requiredExtensions(deviceExtensions.begin(),
                                           deviceExtensions.end());

  for (unsigned int i = 0; i < extensionCount; i++) {
    requiredExtensions.erase(exts[i].extensionName);
  }

  free(exts);

  return requiredExtensions.empty();
}

std::string VSetup::get_physical_device_name(VkPhysicalDevice device) {

  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(device, &props);

  return std::string(props.deviceName, props.deviceName + 255);
}

QueueFamilies VSetup::get_queue_families(vkInstanceHolder inst,
                                         VkSurfaceKHR surface,
                                         VkPhysicalDevice device) {
  return rs_vsetup_get_queue_families(inst, surface, device);
}

std::vector<VkPhysicalDevice>
VSetup::physical_devices(vkInstanceHolder inst, VkSurfaceKHR surface,
                         uint32_t *suitableIndex) {
  VkPhysicalDevice *devices;
  size_t deviceCount;
  rs_vsetup_get_physical_devices(inst, surface, devices, &deviceCount,
                                 suitableIndex);
  return std::vector<VkPhysicalDevice>(devices, devices + deviceCount);
};

SwapchainCapabilities VSetup::get_swapchain_capabilites(VkPhysicalDevice device,
                                                        VkSurfaceKHR surface,
                                                        QueueFamilies familes) {

  // we have to "make sure the surface is supported by the physical device"
  VkBool32 gFamilySupported = false;
  VkBool32 pFamilySupported = false;
  if (familes.graphicsFamily != -1) {
    VK_CMD(vkGetPhysicalDeviceSurfaceSupportKHR(device, familes.graphicsFamily,
                                                surface, &gFamilySupported));
  }
  if (familes.presentFamily != -1) {
    VK_CMD(vkGetPhysicalDeviceSurfaceSupportKHR(device, familes.presentFamily,
                                                surface, &pFamilySupported));
  }

  SwapchainCapabilities swap;

  // early return if we can't even get the swapchain capabilities
  if (!gFamilySupported && !pFamilySupported) {
    swap.valid = false;
    return swap;
  } else {
    swap.valid = true;
  }

  // Get the capabilities of the swapchain (...if we can.).
  VK_CMD(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface,
                                                   &swap.capabilities));

  // Get the formats of the swapchain
  uint32_t formatCount;
  VK_CMD(vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount,
                                              nullptr));

  if (formatCount != 0) {
    auto formats =
        (VkSurfaceFormatKHR *)malloc(formatCount * sizeof(VkSurfaceFormatKHR));
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount,
                                             formats) == VK_SUCCESS) {
      for (unsigned int i = 0; i < formatCount; i++) {
        swap.formats.push_back(formats[i]);
      }
    };

    free(formats);
  }

  // Get the supported presentation modes.
  uint32_t presentModeCount;
  VK_CMD(vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface,
                                                   &presentModeCount, nullptr));

  if (presentModeCount != 0) {
    auto modes =
        (VkPresentModeKHR *)malloc(formatCount * sizeof(VkPresentModeKHR));
    VK_CMD(vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface,
                                                     &presentModeCount, modes));

    for (unsigned int i = 0; i < presentModeCount; i++) {
      swap.presentModes.push_back(modes[i]);
    }

    free(modes);
  }

  return swap;
}

extern "C" signed int
vsetup_physical_device_suitability(vkInstanceHolder inst, VkSurfaceKHR surface,
                                   VkPhysicalDevice *device) {
  size_t score = 0;

  // Get the properties and features of our graphics cards.
  VkPhysicalDeviceProperties props;
  VkPhysicalDeviceFeatures features;
  vkGetPhysicalDeviceProperties(*device, &props);
  vkGetPhysicalDeviceFeatures(*device, &features);

  auto families = VSetup::get_queue_families(inst, surface, *device);

  auto swapchain_support =
      VSetup::get_swapchain_capabilites(*device, surface, families);

  // Check for mandatory features. Anything not here should just not be
  // considered suitable.
  // We log the missing features appropriately.
  std::vector<std::tuple<std::string, bool>> prereqs = {
      {"support geometry shaders", features.geometryShader},
      {"support presentation queues", families.presentSupport},
      {"have a graphics family", families.graphicsFamily != -1},
      {"have a present family", families.presentFamily != -1},
      {"support the required extensions",
       VSetup::physical_device_extension_support(*device)},
      {"any supported formats", !swapchain_support.formats.empty()},
      {"any present modes", !swapchain_support.presentModes.empty()},
      // yeah this one should never be hit because the previous ones will
      // guarantee this isn't valid but it's here just in case.
      {"validly reported swapchain capabilities", swapchain_support.valid},
  };
  for (auto prereq : prereqs) {
    if (!std::get<1>(prereq)) {
      println("[WARNING] {} doesn't {}, will not be selectable\n",
              props.deviceName, std::get<0>(prereq).c_str());
      score = -1;
      return -1;
    }
  }

  score += (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU);

  return score;
}
