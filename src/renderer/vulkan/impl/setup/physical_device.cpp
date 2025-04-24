#include "../../vulkan.hpp"
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <set>
#include <tuple>
#include <vulkan/vulkan_core.h>

void VulkanRenderer::choose_physical_device() {
  auto inst = mWindow->vk_instance();

  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices(inst, &deviceCount, nullptr);

  if (deviceCount == 0) {
    throw new std::runtime_error("No Vulkan devices found\n");
  }

  printf("Found %d Vulkan devices\n", deviceCount);

  auto devices =
      (VkPhysicalDevice *)malloc(sizeof(VkPhysicalDevice) * deviceCount);

  vkEnumeratePhysicalDevices(inst, &deviceCount, devices);

  size_t deviceScore = 0;
  for (int i = 0; i < deviceCount; i++) {
    auto device = devices[i];
    auto score = physical_device_suitability(device);
    if (score >= 0) {
      mPhysicalDevices.push_back(device);
      if (score >= deviceScore) {
        deviceScore = score;
        mPhysicalDeviceIndex = mPhysicalDevices.size();
      }
    }
  }

  if (mPhysicalDevices.size() == 0) {
    throw std::runtime_error("Failed to find a suitable GPU to render to");
  } else {
    printf("Chosen GPU: %s\n",
           get_physical_device_name(this->physical_device()).c_str());
  }
}

VkPhysicalDevice VulkanRenderer::physical_device() {
  while (mPhysicalDeviceIndex > 0) {
    if (mPhysicalDevices.size() >= mPhysicalDeviceIndex) {
      return mPhysicalDevices.at(mPhysicalDeviceIndex);
    } else {
      printf("[WARNING] Device %ld not valid. Trying one below.\n",
             mPhysicalDeviceIndex);
      mPhysicalDeviceIndex -= 1;
    }
  }
  throw std::runtime_error("No valid Vulkan devices were found");
}

size_t VulkanRenderer::physical_device_suitability(VkPhysicalDevice device) {
  size_t score = 0;

  // Get the properties and features of our graphics cards.
  VkPhysicalDeviceProperties props;
  VkPhysicalDeviceFeatures features;
  vkGetPhysicalDeviceProperties(device, &props);
  vkGetPhysicalDeviceFeatures(device, &features);

  auto families = get_queue_families(device);

  // Check for mandatory features. Anything not here should just not be
  // considered suitable.
  // We log the missing features appropriately.
  std::vector<std::tuple<std::string, bool>> prereqs = {
      {"support geometry shaders", features.geometryShader},
      {"support presentation queues", families.presentSupport},
      {"have a graphics family", families.graphicsFamily.has_value()},
      {"have a present family", families.presentFamily.has_value()},
      {"support the required extensions",
       physical_device_extension_support(device)},
  };
  for (auto prereq : prereqs) {
    if (!std::get<1>(prereq)) {
      printf("[WARNING] %s doesn't %s, will not be selectable\n",
             props.deviceName, std::get<0>(prereq).c_str());
      score = -1;
      return score;
    }
  }

  score += (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU);

  return score;
}

bool VulkanRenderer::physical_device_extension_support(
    VkPhysicalDevice device) {
  uint32_t extensionCount;
  vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                       nullptr);

  std::vector<VkExtensionProperties> availableExtensions(extensionCount);
  vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount,
                                       availableExtensions.data());

  std::set<std::string> requiredExtensions(deviceExtensions.begin(),
                                           deviceExtensions.end());

  for (const auto &extension : availableExtensions) {
    requiredExtensions.erase(extension.extensionName);
  }

  return requiredExtensions.empty();
}

std::string VulkanRenderer::get_physical_device_name(VkPhysicalDevice device) {

  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(device, &props);

  return std::string(props.deviceName, props.deviceName + 255);
}
