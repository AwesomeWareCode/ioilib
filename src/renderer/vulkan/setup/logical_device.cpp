#include "ioilib/utils/print.hpp"
#include "vsetup.hpp"
#include <cstddef>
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

  // If we have dynamic rendering, enable it, but otherwise we want Vulkan 1.0
  // compatibility.
  PFN_vkGetPhysicalDeviceFeatures2 _vkGetPhysicalDeviceFeatures2 =
      (PFN_vkGetPhysicalDeviceFeatures2)vkGetInstanceProcAddr(
          this->renderer()->window()->vk_instance(),
          "vkGetPhysicalDeviceFeatures2");
  VkPhysicalDeviceVulkan13Features features13 = {
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
      .pNext = NULL,
  };
  VkPhysicalDeviceFeatures2 features2 = {
      .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
      .pNext = &features13,
  };
  if (_vkGetPhysicalDeviceFeatures2) {
    _vkGetPhysicalDeviceFeatures2(physical_device(), &features2);
  }
  VkPhysicalDeviceFeatures features{
      .samplerAnisotropy = VK_FALSE,
  };
  VkDeviceCreateInfo createInfo = {
      .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
      .pNext = _vkGetPhysicalDeviceFeatures2 ? &features2 : NULL,
      .queueCreateInfoCount = (uint32_t)queueCreateInfoSize,
      .pQueueCreateInfos = queueCreateInfos,
      .enabledExtensionCount = (uint32_t)deviceExtensionsFull.size(),
      .ppEnabledExtensionNames = deviceExtensionsFull.data(),
      .pEnabledFeatures = _vkGetPhysicalDeviceFeatures2 ? NULL : &features,
  };

  VkResult res =
      vkCreateDevice(physical_device(), &createInfo, nullptr, &mLogicalDevice);
  if (res != VK_SUCCESS) {
    VkDeviceCreateInfo createInfo = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = _vkGetPhysicalDeviceFeatures2 ? &features2 : NULL,
        .queueCreateInfoCount = (uint32_t)queueCreateInfoSize,
        .pQueueCreateInfos = queueCreateInfos,
        .enabledExtensionCount = (uint32_t)deviceExtensionsBare.size(),
        .ppEnabledExtensionNames = deviceExtensionsBare.data(),
        .pEnabledFeatures = _vkGetPhysicalDeviceFeatures2 ? NULL : &features,
    };

    VK_CMD(vkCreateDevice(physical_device(), &createInfo, nullptr,
                          &mLogicalDevice));
  }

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
