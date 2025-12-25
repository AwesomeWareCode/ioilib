#include "../../../platform/shared/window.hpp"
#include "../vulkan.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include <vulkan/vulkan_core.h>

#pragma once

struct SwapchainCapabilities {
  bool valid = true;
  VkSurfaceCapabilitiesKHR capabilities;
  std::vector<VkSurfaceFormatKHR> formats;
  std::vector<VkPresentModeKHR> presentModes;
};

struct QueueFamilies {
  int32_t graphicsFamily;
  int32_t presentFamily;
  VkBool32 presentSupport;
};

class VSetup : public HasVulkanRenderer {
  struct rs_VSetup *mRS;

  // Gives a score to a PhysicalDevice based on how suitable it is.
  // Returns -1 if it's not at all.
  static signed int physical_device_suitability(VkSurfaceKHR surface,
                                                VkPhysicalDevice device);
  // Get's a PhysicalDevice's name
  std::string get_physical_device_name(VkPhysicalDevice device);

  ~VSetup();

  friend class CommandPool;

public:
  static VSetup *create(VulkanRenderer *, size_t idx);

  // Get the logical device
  VkDevice logical_device();

  // Return the device we currently have selected.
  VkPhysicalDevice physical_device();

  // Return the number of physical devices
  size_t physical_device_num();

  VkQueue graphics_queue();
  VkQueue present_queue();

  // Get the capabilities of a swapchain
  static SwapchainCapabilities
  get_swapchain_capabilites(VkPhysicalDevice device, VkSurfaceKHR surface,
                            QueueFamilies familes);

  // Return the array of physical devices, sorted by capability
  static std::vector<VkPhysicalDevice>
  physical_devices(vkInstanceHolder inst, VkSurfaceKHR surface,
                   uint32_t *suitableIndex);

  // Get the queue families for a PhysicalDevice
  static QueueFamilies get_queue_families(vkInstanceHolder inst,
                                          VkSurfaceKHR surface,
                                          VkPhysicalDevice device);

  // Check whether a PhysicalDevice supports all the extensions
  static bool physical_device_extension_support(VkPhysicalDevice device);
};

// The device extensions that we wanna check for support for.
const std::array<const char *, 2> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
    VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,

};
