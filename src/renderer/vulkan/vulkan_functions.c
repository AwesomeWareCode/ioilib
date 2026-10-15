#ifdef _WIN32
#include <windows.h>
#endif
#include "vulkan_functions.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include "include/vulkan/vulkan_win32.h"
#endif

#ifdef __linux__
#include "include/vulkan/vulkan_wayland.h"
#endif

#ifdef _WIN32
#include <windows.h>
#else
#define __USE_GNU
#include <dlfcn.h>
#endif

#include "include/vulkan/vk_enum_string_helper.h"

ioilib_vulkan_table IL_VK_TABLE;

static const char *validation_layer = "VK_LAYER_KHRONOS_validation";

VkInstance vk_instantiate() {

#ifdef _WIN32
  const char *vname = "vulkan-1.dll";
  HMODULE lib = LoadLibrary(vname);
#elif __APPLE__
  const char *vname = vname;
  void *lib = dlopen(vname, RTLD_LAZY | RTLD_GLOBAL);
#else
  const char *vname = "libvulkan.so";
  void *lib = dlopen(vname, RTLD_LAZY | RTLD_GLOBAL);
#endif
  if (!lib) {
#ifdef __linux__
    vname = "libvulkan.so.1";
    lib = dlopen(vname, RTLD_LAZY | RTLD_GLOBAL);
    if (!lib)
#endif
    {
      printf("[WARNING] %s not found! Refusing to use OpenGL!\n", vname);
      return NULL;
    }
  }

#ifdef _WIN32
#define LOAD_VK_FUNC(x)                                                        \
  IL_VK_TABLE._##x = (PFN_##x)GetProcAddress(lib, #x);                         \
  if (!IL_VK_TABLE._##x) {                                                     \
    printf(#x " not found in %s, not continuing with Vulkan\n", vname);        \
  }
#else
#define LOAD_VK_FUNC(x)                                                        \
  IL_VK_TABLE._##x = (PFN_##x)dlsym(lib, #x);                                  \
  if (!IL_VK_TABLE._##x) {                                                     \
    printf(#x " not found in %s, not continuing with Vulkan\n", vname);        \
  }
#endif

  LOAD_VK_FUNC(vkGetInstanceProcAddr);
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
  LOAD_VK_FUNC(vkEnumerateInstanceExtensionProperties);
  LOAD_VK_FUNC(vkEnumerateInstanceLayerProperties);
#ifdef __linux__
#if !defined(IOILIB_NO_DRM)
  LOAD_VK_FUNC(vkGetPhysicalDeviceDisplayPropertiesKHR);
  LOAD_VK_FUNC(vkGetPhysicalDeviceDisplayPlanePropertiesKHR);
  LOAD_VK_FUNC(vkGetDisplayPlaneSupportedDisplaysKHR);
  LOAD_VK_FUNC(vkGetDisplayModePropertiesKHR);
  LOAD_VK_FUNC(vkGetDisplayPlaneCapabilitiesKHR);
  LOAD_VK_FUNC(vkCreateDisplayPlaneSurfaceKHR);
#endif
#endif

  uint32_t propCount = 0;
  VkExtensionProperties *extProps = NULL;
  vkEnumerateInstanceExtensionProperties(NULL, &propCount, NULL);
  extProps = malloc(sizeof(VkExtensionProperties) * propCount);
  vkEnumerateInstanceExtensionProperties(NULL, &propCount, extProps);

  uint32_t layerCount = 0;
  VkLayerProperties *layerProps = NULL;
  vkEnumerateInstanceLayerProperties(&layerCount, NULL);
  layerProps = malloc(sizeof(VkLayerProperties) * layerCount);
  vkEnumerateInstanceLayerProperties(&layerCount, layerProps);

  const char *enabled_extension_names[] = {
      VK_KHR_SURFACE_EXTENSION_NAME,
      VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME,

#ifdef _WIN32
      VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
#endif
#ifdef __linux__
      VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME,
      VK_EXT_ACQUIRE_DRM_DISPLAY_EXTENSION_NAME,
      VK_EXT_DIRECT_MODE_DISPLAY_EXTENSION_NAME,
      VK_KHR_DISPLAY_EXTENSION_NAME,
#endif
  };

  VkApplicationInfo applInf = {0};
  applInf.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  applInf.pApplicationName = "ioilib application (vulkan)";
  applInf.applicationVersion = VK_MAKE_VERSION(1, 1, 0);
  applInf.pEngineName = "ioilib";
  applInf.engineVersion = VK_MAKE_VERSION(1, 1, 0);
  applInf.apiVersion = VK_MAKE_VERSION(1, 1, 0);

  VkInstanceCreateInfo createInf = {0};
  createInf.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInf.ppEnabledExtensionNames = enabled_extension_names;
  createInf.enabledExtensionCount =
      sizeof(enabled_extension_names) / sizeof(*enabled_extension_names);

#ifdef IOILIB_DEBUG
  createInf.ppEnabledLayerNames = &validation_layer;
  createInf.enabledLayerCount = 1;
#else
  createInf.enabledLayerCount = 0;
#endif

  VkInstance inst = NULL;
#define VK_CMD(cmd)                                                            \
  do {                                                                         \
    VkResult res = cmd;                                                        \
    if (res != VK_SUCCESS) {                                                   \
      printf("Error at %s:%d\n%s\n", __FILE__, __LINE__,                       \
             string_VkResult(res));                                            \
    }                                                                          \
  } while (0);
  VK_CMD(vkCreateInstance(&createInf, NULL, &inst));
  return inst;
}
