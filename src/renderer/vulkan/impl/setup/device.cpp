#include "../../vulkan.hpp"
#include <cstdint>
#include <set>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

void VulkanRenderer::setup_logical_device() {

  float queuePriority = 1.0f;

  // We wanna create a queue for each queue family.
  std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
  auto families = get_queue_families(this->physical_device());
  for (uint32_t queueFamily : {
           families.graphicsFamily.value(),
           families.presentFamily.value(),
       }) {

    queueCreateInfos.push_back(
        {.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
         .queueFamilyIndex = queueFamily,
         .queueCount = 1,
         .pQueuePriorities = &queuePriority});
  }

  // No features because we wanna support Vulkan 1.0.
  VkPhysicalDeviceFeatures features{};
  VkDeviceCreateInfo createInfo{
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .queueCreateInfoCount = (uint32_t)queueCreateInfos.size(),
      .pQueueCreateInfos = queueCreateInfos.data(),
      .enabledExtensionCount = (uint32_t)deviceExtensions.size(),
      .ppEnabledExtensionNames = deviceExtensions.data(),
      .pEnabledFeatures = &features,
  };

  if (vkCreateDevice(physical_device(), &createInfo, nullptr,
                     &mLogicalDevice) != VK_SUCCESS) {
    throw std::runtime_error("Failed to create logical device\n");
  }

  // Get the queues.
  vkGetDeviceQueue(mLogicalDevice, families.graphicsFamily.value(), 0,
                   &mQueues.graphicsQueue);
  vkGetDeviceQueue(mLogicalDevice, families.presentFamily.value(), 1,
                   &mQueues.presentQueue);
}

VulkanRenderer::QueueFamilies
VulkanRenderer::get_queue_families(VkPhysicalDevice device) {
  QueueFamilies indices;

  uint32_t queueFamilyCount = 0;

  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

  VkQueueFamilyProperties *familiesRaw = (VkQueueFamilyProperties *)malloc(
      sizeof(VkQueueFamilyProperties) * queueFamilyCount);

  std::vector<VkQueueFamilyProperties> families =
      std::vector<VkQueueFamilyProperties>();
  families.reserve(queueFamilyCount);

  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                           familiesRaw);

  for (int i = 0; i <= queueFamilyCount; i++) {
    auto family = familiesRaw[i];

    if (family.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
      indices.graphicsFamily = i;
    }

    vkGetPhysicalDeviceSurfaceSupportKHR(device, i, mWindow->vk_surface(),
                                         &indices.presentSupport);
    if (indices.presentSupport) {
      indices.presentFamily = i;
    }

    families.push_back(family);
    break;
  }

  return indices;
}
