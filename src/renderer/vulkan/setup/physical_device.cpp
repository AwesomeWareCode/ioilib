#include "vsetup.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <ioilib/utils/print.hpp>
#include <set>
#include <tuple>

#include "../vulkan_functions.h"

void VSetup::choose_physical_device(size_t idx, WindowWithVulkanAndGL *win,
                                    bool *avail) {
  auto inst = win->vk_instance();

  uint32_t deviceCount = 0;
  VK_CMD(vkEnumeratePhysicalDevices(inst, &deviceCount, nullptr));

  if (deviceCount == 0) {
    println("No Vulkan devices found, switching to OpenGL\n");
    *avail = false;
    return;
  }
  println("Found {} Vulkan devices", deviceCount);

  auto devices =
      (VkPhysicalDevice *)malloc(sizeof(VkPhysicalDevice) * deviceCount);

  VK_CMD(vkEnumeratePhysicalDevices(inst, &deviceCount, devices));

  bool hasDedicated = false;
  size_t deviceScore = 0;
  for (int i = 0; i < deviceCount; i++) {
    auto device = devices[i];
    auto score = physical_device_suitability(win, device, &hasDedicated);
    if (score >= 0) {
      mPhysicalDevices.push_back(device);
      if (score >= deviceScore) {
        deviceScore = score;
        mPhysicalDeviceIndex = mPhysicalDevices.size();
      }
    }
  }

  free(devices);

/*
 * This backend has enough problems with iGPUs, under Windows drivers it usually
 * doesn't work at all. So we default to OpenGL if there's no dGPUs avaliable.
 * Under Mesa (Linux) though it's fine, so don't do this there..
 */
#ifndef __linux__
  if (!hasDedicated) {
    println("We don't have a dedicated GPU and we're running on Windows. "
            "Fallback to OpenGL.");
    *avail = false;
    return;
  }
#endif

  if (mPhysicalDevices.size() == 0) {
    println("Failed to find a suitable GPU to render to, switching to OpenGL "
            "backend");
    *avail = false;
    return;
  } else {
    // choose the physical device
    this->mPhysicalDevice = nullptr;
    if (mPhysicalDevices.size() > idx) {
      this->mPhysicalDevice = mPhysicalDevices.at(idx);
    } else {
      println("Invalid index given. Picking GPU based on best qualities.");
      while (mPhysicalDeviceIndex >= 0) {
        if (mPhysicalDevices.size() > mPhysicalDeviceIndex) {
          this->mPhysicalDevice = mPhysicalDevices.at(mPhysicalDeviceIndex);
          break;
        } else {
          println("[WARNING] Device {} not valid. Trying one below.",
                  mPhysicalDeviceIndex - 1);
          mPhysicalDeviceIndex -= 1;
        }
      }
    }
    // if it's null, panic
    if (this->mPhysicalDevice == nullptr) {
      println("No valid Vulkan devices found, switching to OpenGL backend.");
      *avail = false;
      return;
    }
    auto physdevice = get_physical_device_name(this->mPhysicalDevice);
    println("Chosen GPU: {}", physdevice.c_str());
  }
}

signed int VSetup::physical_device_suitability(WindowWithVulkanAndGL *win,
                                               VkPhysicalDevice device,
                                               bool *isDedicated) {
  size_t score = 0;

  // Get the properties and features of our graphics cards.
  VkPhysicalDeviceProperties props;
  VkPhysicalDeviceFeatures features;
  vkGetPhysicalDeviceProperties(device, &props);
  vkGetPhysicalDeviceFeatures(device, &features);

  auto families = get_queue_families(win, device);

  auto swapchain_support = get_swapchain_capabilites(device, win, families);

  // Check for mandatory features. Anything not here should just not be
  // considered suitable.
  // We log the missing features appropriately.
  std::vector<std::tuple<std::string, bool>> prereqs = {
      // {"support geometry shaders", features.geometryShader},
      {"support presentation queues", families.presentSupport},
      {"have a graphics family", families.graphicsFamily.has_value()},
      {"have a present family", families.presentFamily.has_value()},
      {"support the required extensions",
       physical_device_extension_support(device)},
      {"any supported formats", !swapchain_support.formats()->empty()},
      {"any present modes", !swapchain_support.present_modes()->empty()},
      // yeah this one should never be hit because the previous ones will
      // guarantee this isn't valid but it's here just in case.
      {"validly reported swapchain capabilities", swapchain_support.valid()},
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
  if (isDedicated) {
    *isDedicated = (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU);
  }

  return score;
}

bool VSetup::physical_device_extension_support(VkPhysicalDevice device) {
  uint32_t extensionCount;
  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              nullptr));

  VkExtensionProperties *exts = (VkExtensionProperties *)malloc(
      extensionCount * sizeof(VkExtensionProperties));

  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              exts));

  std::set<std::string> requiredExtensions(deviceExtensionsBare.begin(),
                                           deviceExtensionsBare.end());

  for (unsigned int i = 0; i < extensionCount; i++) {
    requiredExtensions.erase(exts[i].extensionName);
  }

  free(exts);

  return requiredExtensions.empty();
}
bool VSetup::physical_device_extension_support_drm(VkPhysicalDevice device) {
  uint32_t extensionCount;
  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              nullptr));

  VkExtensionProperties *exts = (VkExtensionProperties *)malloc(
      extensionCount * sizeof(VkExtensionProperties));

  VK_CMD(vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                              exts));

  std::set<std::string> requiredExtensions(deviceExtensionsDRM.begin(),
                                           deviceExtensionsDRM.end());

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

VSetup::QueueFamilies VSetup::get_queue_families(WindowWithVulkanAndGL *win,
                                                 VkPhysicalDevice device) {
  QueueFamilies indices;

  uint32_t queueFamilyCount = 0;

  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

  std::vector<VkQueueFamilyProperties> families =
      std::vector<VkQueueFamilyProperties>();
  families.resize(queueFamilyCount);

  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                           families.data());

  int i = 0;
  for (auto family : families) {
    if (family.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
      indices.graphicsFamily = i;
    }

    VK_CMD(vkGetPhysicalDeviceSurfaceSupportKHR(device, i, win->vk_surface(),
                                                &indices.presentSupport));
    if (indices.presentSupport) {
      indices.presentFamily = i;
    }

    if (indices.graphicsFamily.has_value() &&
        indices.presentFamily.has_value()) {
      break;
    }

    i += 1;
  }

  return indices;
}

VSetup::SwapchainCapabilities
VSetup::get_swapchain_capabilites(VkPhysicalDevice device,
                                  WindowWithVulkanAndGL *win,
                                  QueueFamilies familes) {

  // we have to "make sure the surface is supported by the physical device"
  VkBool32 gFamilySupported = false;
  VkBool32 pFamilySupported = false;
  if (familes.graphicsFamily.has_value()) {
    VK_CMD(vkGetPhysicalDeviceSurfaceSupportKHR(
        device, familes.graphicsFamily.value(), win->vk_surface(),
        &gFamilySupported));
  }
  if (familes.presentFamily.has_value()) {
    VK_CMD(vkGetPhysicalDeviceSurfaceSupportKHR(
        device, familes.presentFamily.value(), win->vk_surface(),
        &pFamilySupported));
  }

  SwapchainCapabilities swap;

  // early return if we can't even get the swapchain capabilities
  if (!gFamilySupported && !pFamilySupported) {
    swap.mValid = false;
    return swap;
  } else {
    swap.mValid = true;
  }

  // Get the capabilities of the swapchain (...if we can.).
  VK_CMD(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, win->vk_surface(),
                                                   &swap.mCapabilities));

  // Get the formats of the swapchain
  uint32_t formatCount;
  VK_CMD(vkGetPhysicalDeviceSurfaceFormatsKHR(device, win->vk_surface(),
                                              &formatCount, nullptr));

  if (formatCount != 0) {
    auto formats =
        (VkSurfaceFormatKHR *)malloc(formatCount * sizeof(VkSurfaceFormatKHR));
    if (vkGetPhysicalDeviceSurfaceFormatsKHR(
            device, win->vk_surface(), &formatCount, formats) == VK_SUCCESS) {
      for (unsigned int i = 0; i < formatCount; i++) {
        swap.mFormats.push_back(formats[i]);
      }
    };

    free(formats);
  }

  // Get the supported presentation modes.
  uint32_t presentModeCount;
  VK_CMD(vkGetPhysicalDeviceSurfacePresentModesKHR(device, win->vk_surface(),
                                                   &presentModeCount, nullptr));

  if (presentModeCount != 0) {
    auto modes =
        (VkPresentModeKHR *)malloc(formatCount * sizeof(VkPresentModeKHR));
    VK_CMD(vkGetPhysicalDeviceSurfacePresentModesKHR(device, win->vk_surface(),
                                                     &presentModeCount, modes));

    for (unsigned int i = 0; i < presentModeCount; i++) {
      swap.mPresentModes.push_back(modes[i]);
    }

    free(modes);
  }

  return swap;
}

VkPhysicalDevice VSetup::physical_device() { return this->mPhysicalDevice; }

size_t VSetup::physical_device_num() { return mPhysicalDevices.size(); };

std::vector<VkPhysicalDevice> VSetup::physical_devices() {
  return mPhysicalDevices;
};
