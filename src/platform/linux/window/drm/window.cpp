#include "window.hpp"
#include "../xkb.h"
#include <cstdint>

#include "../../../../renderer/vulkan/setup/vsetup.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"

DRMWindow::DRMWindow(std::string title, WindowFlags flags, int width,
                     int height)
    : mFlags(flags), mDispatchTable(drm_window_dp_table()) {
#ifdef IOILIB_DEBUG
  mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
  mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
  if (!mVkInstanceHolder) {
  vulkanMissing:
    panic("Vulkan Library (libvulkan.so) not found. Note that OpenGL is not "
          "supported on the DRM backend.");
  }

  if (!load_vulkan_functions(instance_holder_get_instance(mVkInstanceHolder))) {
    goto vulkanMissing;
  };

  if (has_xkb()) {
    mXKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    mXKBKeymap = xkb_keymap_new_from_names(mXKBContext, nullptr,
                                           XKB_KEYMAP_COMPILE_NO_FLAGS);
    mXKBState = xkb_state_new(mXKBKeymap);
  }

  tcgetattr(0, &mTermiosOld);
  cfmakeraw(&mTermios);
  tcsetattr(0, TCSANOW, &mTermios);
  auto inst = instance_holder_get_instance(mVkInstanceHolder);

  // enumerate physical devices to find the one matching the given
  // gbm device.
  std::vector<VkPhysicalDevice> physDevices;
  uint32_t physDeviceNum;
  VK_CMD(vkEnumeratePhysicalDevices(inst, &physDeviceNum, NULL));
  physDevices.resize(physDeviceNum);
  VK_CMD(vkEnumeratePhysicalDevices(inst, &physDeviceNum, physDevices.data()));

  if (physDevices.size() < 0) {
    panic("ioilib: no physical devices found.");
  }

  VkPhysicalDevice physDevice = nullptr;
  char pciName[16];

  for (uint32_t i = 0; i < physDeviceNum; i++) {
    VkPhysicalDeviceProperties deviceProperties;
    vkGetPhysicalDeviceProperties(physDevices[i], &deviceProperties);
    if (VSetup::physical_device_extension_support_drm(physDevices[i])) {
      println("setting up on {}", deviceProperties.deviceName);

      VkPhysicalDevicePCIBusInfoPropertiesEXT pci_props = {
          .sType =
              VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT,
      };
      VkPhysicalDeviceProperties2KHR props = {
          .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2_KHR,
          .pNext = &pci_props,
      };
      vkGetPhysicalDeviceProperties2(physDevices[i], &props);
      snprintf(pciName, 16, "%04X:%02X:%02X.%01X", pci_props.pciDomain,
               pci_props.pciBus, pci_props.pciDevice, pci_props.pciFunction);
      physDevice = physDevices[i];
      break;
    };
  }

  if (!physDevice) {
    println("No DRM-capable Vulkan devices found.");
  }

  mDRMWindowRS = new_drm_window(pciName, this);

  uint32_t displayPropertyCount = 0;
  vkGetPhysicalDeviceDisplayPropertiesKHR(physDevice, &displayPropertyCount,
                                          NULL);
  VkDisplayPropertiesKHR *pDisplayProperties =
      new VkDisplayPropertiesKHR[displayPropertyCount];
  vkGetPhysicalDeviceDisplayPropertiesKHR(physDevice, &displayPropertyCount,
                                          pDisplayProperties);

  uint32_t planePropertyCount;
  vkGetPhysicalDeviceDisplayPlanePropertiesKHR(physDevice, &planePropertyCount,
                                               NULL);
  VkDisplayPlanePropertiesKHR *pPlaneProperties =
      new VkDisplayPlanePropertiesKHR[planePropertyCount];
  vkGetPhysicalDeviceDisplayPlanePropertiesKHR(physDevice, &planePropertyCount,
                                               pPlaneProperties);

  VkDisplayKHR display = VK_NULL_HANDLE;
  VkDisplayModeKHR displayMode;
  VkDisplayModePropertiesKHR *pModeProperties;
  bool foundMode = false;

  for (uint32_t i = 0; i < displayPropertyCount; ++i) {
    display = pDisplayProperties[i].display;
    uint32_t modeCount;
    vkGetDisplayModePropertiesKHR(physDevice, display, &modeCount, NULL);
    pModeProperties = new VkDisplayModePropertiesKHR[modeCount];
    vkGetDisplayModePropertiesKHR(physDevice, display, &modeCount,
                                  pModeProperties);

    for (uint32_t j = 0; j < modeCount; ++j) {
      const VkDisplayModePropertiesKHR *mode = &pModeProperties[j];

      if (mode->parameters.visibleRegion.width == this->width() &&
          mode->parameters.visibleRegion.height == this->height()) {
        displayMode = mode->displayMode;
        foundMode = true;
        break;
      }
    }
    if (foundMode) {
      break;
    }
    delete[] pModeProperties;
  }

  if (!foundMode) {
    panic("Can't find a display and a display mode!");
  }

  // Search for a best plane we can use
  uint32_t bestPlaneIndex = UINT32_MAX;
  VkDisplayKHR *pDisplays = NULL;
  for (uint32_t i = 0; i < planePropertyCount; i++) {
    uint32_t planeIndex = i;
    uint32_t displayCount;
    vkGetDisplayPlaneSupportedDisplaysKHR(physDevice, planeIndex, &displayCount,
                                          NULL);
    if (pDisplays) {
      delete[] pDisplays;
    }
    pDisplays = new VkDisplayKHR[displayCount];
    vkGetDisplayPlaneSupportedDisplaysKHR(physDevice, planeIndex, &displayCount,
                                          pDisplays);

    // Find a display that matches the current plane
    bestPlaneIndex = UINT32_MAX;
    for (uint32_t j = 0; j < displayCount; j++) {
      if (display == pDisplays[j]) {
        bestPlaneIndex = i;
        break;
      }
    }
    if (bestPlaneIndex != UINT32_MAX) {
      break;
    }
  }

  if (bestPlaneIndex == UINT32_MAX) {
    panic("Can't find a plane for displaying!");
  }

  VkDisplayPlaneCapabilitiesKHR planeCap;
  vkGetDisplayPlaneCapabilitiesKHR(physDevice, displayMode, bestPlaneIndex,
                                   &planeCap);
  VkDisplayPlaneAlphaFlagBitsKHR alphaMode = (VkDisplayPlaneAlphaFlagBitsKHR)0;

  if (planeCap.supportedAlpha &
      VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR) {
    alphaMode = VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR;
  } else if (planeCap.supportedAlpha &
             VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR) {
    alphaMode = VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR;
  } else if (planeCap.supportedAlpha & VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR) {
    alphaMode = VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR;
  } else if (planeCap.supportedAlpha & VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR) {
    alphaMode = VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR;
  }

  VkDisplaySurfaceCreateInfoKHR surfaceInfo{
      .sType = VK_STRUCTURE_TYPE_DISPLAY_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .displayMode = displayMode,
      .planeIndex = bestPlaneIndex,
      .planeStackIndex = pPlaneProperties[bestPlaneIndex].currentStackIndex,
      .transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
      .globalAlpha = 1.0,
      .alphaMode = alphaMode,
      .imageExtent = {
          .width = (uint32_t)this->width(),
          .height = (uint32_t)this->height(),
      }};

  vkCreateDisplayPlaneSurfaceKHR(inst, &surfaceInfo, NULL, &mVKSurface);
}
