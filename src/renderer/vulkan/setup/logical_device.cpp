#include "ioilib/utils/print.hpp"
#include "vsetup.hpp"
#include <cstdint>
#include <set>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

void VSetup::setup_logical_device() {
  float queuePriority = 1.0f;

  // We wanna create a queue for each queue family.
  VkDeviceQueueCreateInfo queueCreateInfos[2];
  int queueCreateInfoSize = 0;

  auto families =
      get_queue_families(this->renderer()->window(), this->physical_device());

  if (families.graphicsFamily.has_value()) {
    queueCreateInfos[queueCreateInfoSize++] = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = families.graphicsFamily.value(),
        .queueCount = 1,
        .pQueuePriorities = &queuePriority};
  }

  if (families.presentFamily.has_value()) {
    if (families.graphicsFamily.has_value()) {
      if (families.graphicsFamily.value() != families.presentFamily.value()) {
        queueCreateInfos[queueCreateInfoSize++] = {
            .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .queueFamilyIndex = families.presentFamily.value(),
            .queueCount = 1,
            .pQueuePriorities = &queuePriority};
      }
    } else {
      queueCreateInfos[queueCreateInfoSize++] = {
          .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
          .queueFamilyIndex = families.presentFamily.value(),
          .queueCount = 1,
          .pQueuePriorities = &queuePriority};
    }
  }

  // No features because we wanna support Vulkan 1.0.
  VkPhysicalDeviceFeatures features{
      .samplerAnisotropy = VK_FALSE,
  };
  VkDeviceCreateInfo createInfo = {};

  createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  createInfo.queueCreateInfoCount = (uint32_t)queueCreateInfoSize;
  createInfo.pQueueCreateInfos = queueCreateInfos;
  createInfo.enabledExtensionCount = (uint32_t)deviceExtensions.size();
  createInfo.ppEnabledExtensionNames = deviceExtensions.data();
  createInfo.pEnabledFeatures = &features;

  VK_CMD(
      vkCreateDevice(physical_device(), &createInfo, nullptr, &mLogicalDevice));

  // Get the queues.

  if (families.graphicsFamily.has_value()) {
    vkGetDeviceQueue(mLogicalDevice, families.graphicsFamily.value(), 0,
                     &mQueues.graphicsQueue);
  }

  if (families.presentFamily.has_value()) {
    vkGetDeviceQueue(mLogicalDevice, families.presentFamily.value(), 0,
                     &mQueues.presentQueue);
  }
}
