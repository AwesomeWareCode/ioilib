#include "../memory/memory.hpp"
#include "vsetup.hpp"
#include <cstdint>
#include <set>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

void VSetup::setup_logical_device() {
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

  if (vkCreateDevice(physical_device(), &createInfo, &gAllocator,
                     &mLogicalDevice) != VK_SUCCESS) {
    panic("Failed to create logical device\n");
  }

  // Get the queues.
  vkGetDeviceQueue(mLogicalDevice, families.graphicsFamily.value(), 0,
                   &mQueues.graphicsQueue);
  vkGetDeviceQueue(mLogicalDevice, families.presentFamily.value(), 0,
                   &mQueues.presentQueue);
}
