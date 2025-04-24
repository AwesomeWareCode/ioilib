#include "vsetup.hpp"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

VSetup::SwapchainSupport::SwapchainSupport(VkPhysicalDevice device,
                                           WindowWithVulkan *win) {
  // Get the capabilities of the swapchain.
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, win->vk_surface(),
                                            &mCapabilities);

  // Get the formats of the swapchain
  uint32_t formatCount;
  vkGetPhysicalDeviceSurfaceFormatsKHR(device, win->vk_surface(), &formatCount,
                                       nullptr);

  if (formatCount != 0) {
    auto formats =
        (VkSurfaceFormatKHR *)malloc(formatCount * sizeof(VkSurfaceFormatKHR));
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, win->vk_surface(),
                                         &formatCount, formats);

    for (int i = 0; i < formatCount; i++) {
      this->mFormats.push_back(formats[i]);
    }

    free(formats);
  }

  // Get the supported presentation modes.
  uint32_t presentModeCount;
  vkGetPhysicalDeviceSurfacePresentModesKHR(device, win->vk_surface(),
                                            &presentModeCount, nullptr);

  if (presentModeCount != 0) {
    auto modes =
        (VkPresentModeKHR *)malloc(formatCount * sizeof(VkPresentModeKHR));
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, win->vk_surface(),
                                              &presentModeCount, modes);

    for (int i = 0; i < presentModeCount; i++) {
      this->mPresentModes.push_back(modes[i]);
    }

    free(modes);
  }
}