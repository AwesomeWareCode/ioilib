#include "vulkan_functions.h"
#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#define __USE_GNU
#include <dlfcn.h>
#endif

ioilib_vulkan_table IL_VK_TABLE;

bool load_vulkan_functions(VkInstance inst) {
  const char *vname = "libvulkan.so";
/* Annoying, because we also load the library in the instance loader...but we do
 * it in Rust, and the Rust bindings (vulkanalia) has its own import of
 * libloading, amidst other problems, disallowing us from actually getting the
 * handle it loads. */
#ifdef _WIN32
  HMODULE lib = LoadLibrary("vulkan-1.dll");
#elif __APPLE__
  void *lib = dlopen("libvulkan.dylib", RTLD_LAZY | RTLD_GLOBAL);
#else
  void *lib = dlopen(vname, RTLD_LAZY | RTLD_GLOBAL);
#endif
  if (!lib) {
#ifdef __linux__
    vname = "libvulkan.so.1";
    lib = dlopen(vname, RTLD_LAZY | RTLD_GLOBAL);
    if (!lib)
#endif
    {
      return false;
    }
  }

#ifdef _WIN32
  IL_VK_TABLE._vkGetInstanceProcAddr =
      (PFN_vkGetInstanceProcAddr)GetProcAddress(lib, "vkGetInstanceProcAddr");
#else
  IL_VK_TABLE._vkGetInstanceProcAddr =
      (PFN_vkGetInstanceProcAddr)dlsym(lib, "vkGetInstanceProcAddr");
#endif

  if (!IL_VK_TABLE._vkGetInstanceProcAddr) {
    printf(
        "vkGetInstanceProcAddr not found in %s (\?\?\?\?), not continuing with "
        "Vulkan\n",
        vname);
    return false;
  }

#define LOAD_VK_FUNC(x)                                                        \
  IL_VK_TABLE._##x = (PFN_##x)IL_VK_TABLE._vkGetInstanceProcAddr(inst, #x);    \
  if (!IL_VK_TABLE._##x) {                                                     \
    printf(#x " not found in %s, not continuing with Vulkan\n", vname);        \
  }

  LOAD_VK_FUNC(vkCreateInstance);
  LOAD_VK_FUNC(vkDestroyInstance);
  LOAD_VK_FUNC(vkEnumeratePhysicalDevices);
  LOAD_VK_FUNC(vkGetPhysicalDeviceFeatures);
  LOAD_VK_FUNC(vkGetPhysicalDeviceProperties);
  LOAD_VK_FUNC(vkGetPhysicalDeviceQueueFamilyProperties);
  LOAD_VK_FUNC(vkGetPhysicalDeviceMemoryProperties);
  LOAD_VK_FUNC(vkGetInstanceProcAddr);
  LOAD_VK_FUNC(vkGetDeviceProcAddr);
  LOAD_VK_FUNC(vkCreateDevice);
  LOAD_VK_FUNC(vkDestroyDevice);
  LOAD_VK_FUNC(vkEnumerateDeviceExtensionProperties);
  LOAD_VK_FUNC(vkGetDeviceQueue);
  LOAD_VK_FUNC(vkQueueSubmit);
  LOAD_VK_FUNC(vkQueueWaitIdle);
  LOAD_VK_FUNC(vkDeviceWaitIdle);
  LOAD_VK_FUNC(vkAllocateMemory);
  LOAD_VK_FUNC(vkFreeMemory);
  LOAD_VK_FUNC(vkMapMemory);
  LOAD_VK_FUNC(vkUnmapMemory);
  LOAD_VK_FUNC(vkFlushMappedMemoryRanges);
  LOAD_VK_FUNC(vkBindImageMemory);
  LOAD_VK_FUNC(vkGetImageMemoryRequirements);
  LOAD_VK_FUNC(vkCreateFence);
  LOAD_VK_FUNC(vkWaitForFences);
  LOAD_VK_FUNC(vkDestroyFence);
  LOAD_VK_FUNC(vkResetFences);
  LOAD_VK_FUNC(vkCreateSemaphore);
  LOAD_VK_FUNC(vkDestroySemaphore);
  LOAD_VK_FUNC(vkCreateBuffer);
  LOAD_VK_FUNC(vkDestroyBuffer);
  LOAD_VK_FUNC(vkCreateImage);
  LOAD_VK_FUNC(vkDestroyImage);
  LOAD_VK_FUNC(vkGetImageSubresourceLayout);
  LOAD_VK_FUNC(vkCreateImageView);
  LOAD_VK_FUNC(vkDestroyImageView);
  LOAD_VK_FUNC(vkCreateCommandPool);
  LOAD_VK_FUNC(vkDestroyCommandPool);
  LOAD_VK_FUNC(vkResetCommandPool);
  LOAD_VK_FUNC(vkAllocateCommandBuffers);
  LOAD_VK_FUNC(vkFreeCommandBuffers);
  LOAD_VK_FUNC(vkBeginCommandBuffer);
  LOAD_VK_FUNC(vkEndCommandBuffer);
  LOAD_VK_FUNC(vkResetCommandBuffer);
  LOAD_VK_FUNC(vkCmdCopyImage);
  LOAD_VK_FUNC(vkCmdCopyBufferToImage);
  LOAD_VK_FUNC(vkCmdPipelineBarrier);
  LOAD_VK_FUNC(vkCreateShaderModule);
  LOAD_VK_FUNC(vkDestroyShaderModule);
  LOAD_VK_FUNC(vkDestroyPipeline);
  LOAD_VK_FUNC(vkCreatePipelineLayout);
  LOAD_VK_FUNC(vkDestroyPipelineLayout);
  LOAD_VK_FUNC(vkCreateSampler);
  LOAD_VK_FUNC(vkDestroySampler);
  LOAD_VK_FUNC(vkCreateDescriptorSetLayout);
  LOAD_VK_FUNC(vkDestroyDescriptorSetLayout);
  LOAD_VK_FUNC(vkCreateDescriptorPool);
  LOAD_VK_FUNC(vkDestroyDescriptorPool);
  LOAD_VK_FUNC(vkAllocateDescriptorSets);
  LOAD_VK_FUNC(vkFreeDescriptorSets);
  LOAD_VK_FUNC(vkUpdateDescriptorSets);
  LOAD_VK_FUNC(vkCmdBindPipeline);
  LOAD_VK_FUNC(vkCmdBindDescriptorSets);
  LOAD_VK_FUNC(vkCmdClearColorImage);
  LOAD_VK_FUNC(vkCreateGraphicsPipelines);
  LOAD_VK_FUNC(vkCreateFramebuffer);
  LOAD_VK_FUNC(vkDestroyFramebuffer);
  LOAD_VK_FUNC(vkCreateRenderPass);
  LOAD_VK_FUNC(vkDestroyRenderPass);
  LOAD_VK_FUNC(vkCmdSetViewport);
  LOAD_VK_FUNC(vkCmdSetScissor);
  LOAD_VK_FUNC(vkCmdBindIndexBuffer);
  LOAD_VK_FUNC(vkCmdBindVertexBuffers);
  LOAD_VK_FUNC(vkCmdDrawIndexed);
  LOAD_VK_FUNC(vkCmdBlitImage);
  LOAD_VK_FUNC(vkCmdBeginRenderPass);
  LOAD_VK_FUNC(vkCmdEndRenderPass);
  LOAD_VK_FUNC(vkGetPhysicalDeviceFeatures2);
  LOAD_VK_FUNC(vkGetPhysicalDeviceProperties2);
  LOAD_VK_FUNC(vkDestroySurfaceKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceSurfaceSupportKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceSurfaceCapabilitiesKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceSurfaceFormatsKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceSurfacePresentModesKHR);
  LOAD_VK_FUNC(vkCreateSwapchainKHR);
  LOAD_VK_FUNC(vkDestroySwapchainKHR);
  LOAD_VK_FUNC(vkGetSwapchainImagesKHR);
  LOAD_VK_FUNC(vkAcquireNextImageKHR);
  LOAD_VK_FUNC(vkQueuePresentKHR);
#ifdef __linux__
  LOAD_VK_FUNC(vkGetPhysicalDeviceDisplayPropertiesKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceDisplayPlanePropertiesKHR);
  LOAD_VK_FUNC(vkGetDisplayPlaneSupportedDisplaysKHR);
  LOAD_VK_FUNC(vkGetDisplayModePropertiesKHR);
  LOAD_VK_FUNC(vkGetDisplayPlaneCapabilitiesKHR);
  LOAD_VK_FUNC(vkCreateDisplayPlaneSurfaceKHR);
#endif

  return true;
}
