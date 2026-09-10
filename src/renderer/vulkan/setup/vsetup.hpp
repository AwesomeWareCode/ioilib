#include "../vulkan.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#ifdef __APPLE__
#include <vulkan/vulkan_beta.h>
#define APPLE_EXTRA_EXTS 1
#else
#define APPLE_EXTRA_EXTS 0
#endif

#pragma once

class VSetup : public HasVulkanRenderer {
public:
  class SwapchainCapabilities {
    bool mValid = true;
    VkSurfaceCapabilitiesKHR mCapabilities;
    std::vector<VkSurfaceFormatKHR> mFormats;
    std::vector<VkPresentModeKHR> mPresentModes;

    friend class VSetup;
    friend class WindowWithVulkanAndGL;

  public:
    VkSurfaceCapabilitiesKHR *capabilities() { return &mCapabilities; }
    std::vector<VkSurfaceFormatKHR> *formats() { return &mFormats; }
    std::vector<VkPresentModeKHR> *present_modes() { return &mPresentModes; }
    bool valid() { return mValid; }
  };

  struct QueueFamilies {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;
    VkBool32 presentSupport;
  };

private:
  std::vector<VkPhysicalDevice>
      mPhysicalDevices; // Devices (GPUs) that are avaliable to us.
  size_t mPhysicalDeviceIndex = 0;

  // The logical device that's bound to our GPU.
  VkDevice mLogicalDevice = nullptr;

  // The physical device we have selected
  VkPhysicalDevice mPhysicalDevice = nullptr;

  struct Queues {
    VkQueue graphicsQueue = nullptr;
    VkQueue presentQueue = nullptr;
  } mQueues;

protected:
public:
  VSetup() {};
  static VSetup *create(VulkanRenderer *, size_t idx, bool *avail);

  // Initialize the adequate GPUs then set on based on the given idx.
  void choose_physical_device(size_t idx, WindowWithVulkanAndGL *, bool *avail);

  // Gives a score to a PhysicalDevice based on how suitable it is.
  // Returns -1 if it's not at all.
  static signed int physical_device_suitability(WindowWithVulkanAndGL *win,
                                                VkPhysicalDevice device,
                                                bool *isDedicated);
  // Get's a PhysicalDevice's name
  std::string get_physical_device_name(VkPhysicalDevice device);

  // Check whether a PhysicalDevice supports all the extensions
  static bool physical_device_extension_support(VkPhysicalDevice device);

  static bool physical_device_extension_support_drm(VkPhysicalDevice device);

  // Return the device we currently have selected.
  VkPhysicalDevice physical_device();

  // Return the number of physical devices
  size_t physical_device_num();

  // Return the array of physical devices
  std::vector<VkPhysicalDevice> physical_devices();

  // Get the queue families for a PhysicalDevice
  static VSetup::QueueFamilies get_queue_families(WindowWithVulkanAndGL *win,
                                                  VkPhysicalDevice device);

  // Get the capabilities of a swapchain
  static SwapchainCapabilities
  get_swapchain_capabilites(VkPhysicalDevice device, WindowWithVulkanAndGL *win,
                            QueueFamilies familes);

  // Setup the logical device that points to our graphics card.
  void setup_logical_device();

  // Get the logical device
  VkDevice logical_device() { return this->mLogicalDevice; }

  VkQueue graphics_queue() { return this->mQueues.graphicsQueue; }
  VkQueue present_queue() { return this->mQueues.presentQueue; }
  ~VSetup();
};

// The device extensions that we wanna check for support for.
const std::array<const char *, 4 + APPLE_EXTRA_EXTS> deviceExtensionsBare = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
    VK_KHR_MULTIVIEW_EXTENSION_NAME, VK_KHR_MAINTENANCE2_EXTENSION_NAME,
#ifdef __APPLE__
    VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME
#endif
};

const std::array<const char *, 8 + APPLE_EXTRA_EXTS> deviceExtensionsFull = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
    VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
    VK_KHR_MULTIVIEW_EXTENSION_NAME,
    VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
    VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME,
    VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME,
    VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
    VK_KHR_MAINTENANCE2_EXTENSION_NAME,
#ifdef __APPLE__
    VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME,
#endif
};

const std::array<const char *, 12> deviceExtensionsDRM = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
    VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
    VK_KHR_MULTIVIEW_EXTENSION_NAME,
    VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME,
    VK_KHR_MAINTENANCE2_EXTENSION_NAME,
    VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME,
    VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME,
    VK_KHR_EXTERNAL_MEMORY_FD_EXTENSION_NAME,
    VK_EXT_EXTERNAL_MEMORY_DMA_BUF_EXTENSION_NAME,
    VK_EXT_IMAGE_DRM_FORMAT_MODIFIER_EXTENSION_NAME,
    VK_KHR_IMAGE_FORMAT_LIST_EXTENSION_NAME, // required by drm ext
    VK_EXT_QUEUE_FAMILY_FOREIGN_EXTENSION_NAME,
};
