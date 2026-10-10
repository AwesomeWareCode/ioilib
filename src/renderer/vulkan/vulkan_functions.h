#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "include/vulkan/vulkan_core.h"
#include <stdbool.h>

typedef struct ioilib_vulkan_table_t {
  PFN_vkCreateInstance _vkCreateInstance;
  PFN_vkDestroyInstance _vkDestroyInstance;
  PFN_vkEnumeratePhysicalDevices _vkEnumeratePhysicalDevices;
  PFN_vkGetPhysicalDeviceFeatures _vkGetPhysicalDeviceFeatures;
  PFN_vkGetPhysicalDeviceProperties _vkGetPhysicalDeviceProperties;
  PFN_vkGetPhysicalDeviceQueueFamilyProperties
      _vkGetPhysicalDeviceQueueFamilyProperties;
  PFN_vkGetPhysicalDeviceMemoryProperties _vkGetPhysicalDeviceMemoryProperties;
  PFN_vkGetInstanceProcAddr _vkGetInstanceProcAddr;
  PFN_vkGetDeviceProcAddr _vkGetDeviceProcAddr;
  PFN_vkCreateDevice _vkCreateDevice;
  PFN_vkDestroyDevice _vkDestroyDevice;
  PFN_vkEnumerateDeviceExtensionProperties
      _vkEnumerateDeviceExtensionProperties;
  PFN_vkGetDeviceQueue _vkGetDeviceQueue;
  PFN_vkQueueSubmit _vkQueueSubmit;
  PFN_vkQueueWaitIdle _vkQueueWaitIdle;
  PFN_vkDeviceWaitIdle _vkDeviceWaitIdle;
  PFN_vkAllocateMemory _vkAllocateMemory;
  PFN_vkFreeMemory _vkFreeMemory;
  PFN_vkMapMemory _vkMapMemory;
  PFN_vkUnmapMemory _vkUnmapMemory;
  PFN_vkFlushMappedMemoryRanges _vkFlushMappedMemoryRanges;
  PFN_vkBindImageMemory _vkBindImageMemory;
  PFN_vkGetImageMemoryRequirements _vkGetImageMemoryRequirements;
  PFN_vkCreateFence _vkCreateFence;
  PFN_vkDestroyFence _vkDestroyFence;
  PFN_vkResetFences _vkResetFences;
  PFN_vkWaitForFences _vkWaitForFences;
  PFN_vkCreateSemaphore _vkCreateSemaphore;
  PFN_vkDestroySemaphore _vkDestroySemaphore;
  PFN_vkCreateBuffer _vkCreateBuffer;
  PFN_vkDestroyBuffer _vkDestroyBuffer;
  PFN_vkCreateImage _vkCreateImage;
  PFN_vkDestroyImage _vkDestroyImage;
  PFN_vkGetImageSubresourceLayout _vkGetImageSubresourceLayout;
  PFN_vkCreateImageView _vkCreateImageView;
  PFN_vkDestroyImageView _vkDestroyImageView;
  PFN_vkCreateCommandPool _vkCreateCommandPool;
  PFN_vkDestroyCommandPool _vkDestroyCommandPool;
  PFN_vkResetCommandPool _vkResetCommandPool;
  PFN_vkAllocateCommandBuffers _vkAllocateCommandBuffers;
  PFN_vkFreeCommandBuffers _vkFreeCommandBuffers;
  PFN_vkBeginCommandBuffer _vkBeginCommandBuffer;
  PFN_vkEndCommandBuffer _vkEndCommandBuffer;
  PFN_vkResetCommandBuffer _vkResetCommandBuffer;
  PFN_vkCmdCopyImage _vkCmdCopyImage;
  PFN_vkCmdCopyBufferToImage _vkCmdCopyBufferToImage;
  PFN_vkCmdPipelineBarrier _vkCmdPipelineBarrier;
  PFN_vkCreateShaderModule _vkCreateShaderModule;
  PFN_vkDestroyShaderModule _vkDestroyShaderModule;
  PFN_vkDestroyPipeline _vkDestroyPipeline;
  PFN_vkCreatePipelineLayout _vkCreatePipelineLayout;
  PFN_vkDestroyPipelineLayout _vkDestroyPipelineLayout;
  PFN_vkCreateSampler _vkCreateSampler;
  PFN_vkDestroySampler _vkDestroySampler;
  PFN_vkCreateDescriptorSetLayout _vkCreateDescriptorSetLayout;
  PFN_vkDestroyDescriptorSetLayout _vkDestroyDescriptorSetLayout;
  PFN_vkCreateDescriptorPool _vkCreateDescriptorPool;
  PFN_vkDestroyDescriptorPool _vkDestroyDescriptorPool;
  PFN_vkAllocateDescriptorSets _vkAllocateDescriptorSets;
  PFN_vkFreeDescriptorSets _vkFreeDescriptorSets;
  PFN_vkUpdateDescriptorSets _vkUpdateDescriptorSets;
  PFN_vkCmdBindPipeline _vkCmdBindPipeline;
  PFN_vkCmdBindDescriptorSets _vkCmdBindDescriptorSets;
  PFN_vkCmdClearColorImage _vkCmdClearColorImage;
  PFN_vkCreateGraphicsPipelines _vkCreateGraphicsPipelines;
  PFN_vkCreateFramebuffer _vkCreateFramebuffer;
  PFN_vkDestroyFramebuffer _vkDestroyFramebuffer;
  PFN_vkCreateRenderPass _vkCreateRenderPass;
  PFN_vkDestroyRenderPass _vkDestroyRenderPass;
  PFN_vkCmdSetViewport _vkCmdSetViewport;
  PFN_vkCmdSetScissor _vkCmdSetScissor;
  PFN_vkCmdBindIndexBuffer _vkCmdBindIndexBuffer;
  PFN_vkCmdBindVertexBuffers _vkCmdBindVertexBuffers;
  PFN_vkCmdDrawIndexed _vkCmdDrawIndexed;
  PFN_vkCmdBlitImage _vkCmdBlitImage;
  PFN_vkCmdBeginRenderPass _vkCmdBeginRenderPass;
  PFN_vkCmdEndRenderPass _vkCmdEndRenderPass;
  PFN_vkGetPhysicalDeviceFeatures2 _vkGetPhysicalDeviceFeatures2;
  PFN_vkGetPhysicalDeviceProperties2 _vkGetPhysicalDeviceProperties2;
  PFN_vkDestroySurfaceKHR _vkDestroySurfaceKHR;
  PFN_vkGetPhysicalDeviceSurfaceSupportKHR
      _vkGetPhysicalDeviceSurfaceSupportKHR;
  PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR
      _vkGetPhysicalDeviceSurfaceCapabilitiesKHR;
  PFN_vkGetPhysicalDeviceSurfaceFormatsKHR
      _vkGetPhysicalDeviceSurfaceFormatsKHR;
  PFN_vkGetPhysicalDeviceSurfacePresentModesKHR
      _vkGetPhysicalDeviceSurfacePresentModesKHR;
  PFN_vkCreateSwapchainKHR _vkCreateSwapchainKHR;
  PFN_vkDestroySwapchainKHR _vkDestroySwapchainKHR;
  PFN_vkGetSwapchainImagesKHR _vkGetSwapchainImagesKHR;
  PFN_vkAcquireNextImageKHR _vkAcquireNextImageKHR;
  PFN_vkQueuePresentKHR _vkQueuePresentKHR;

  PFN_vkEnumerateInstanceExtensionProperties
      _vkEnumerateInstanceExtensionProperties;
  PFN_vkEnumerateInstanceLayerProperties _vkEnumerateInstanceLayerProperties;
#ifdef __linux__
#if !defined(IOILIB_NO_DRM)
  PFN_vkGetPhysicalDeviceDisplayPropertiesKHR
      _vkGetPhysicalDeviceDisplayPropertiesKHR;
  PFN_vkGetPhysicalDeviceDisplayPlanePropertiesKHR
      _vkGetPhysicalDeviceDisplayPlanePropertiesKHR;
  PFN_vkGetDisplayPlaneSupportedDisplaysKHR
      _vkGetDisplayPlaneSupportedDisplaysKHR;
  PFN_vkGetDisplayModePropertiesKHR _vkGetDisplayModePropertiesKHR;
  PFN_vkGetDisplayPlaneCapabilitiesKHR _vkGetDisplayPlaneCapabilitiesKHR;
  PFN_vkCreateDisplayPlaneSurfaceKHR _vkCreateDisplayPlaneSurfaceKHR;
#endif
#endif
} ioilib_vulkan_table;

extern ioilib_vulkan_table IL_VK_TABLE;

// bool vk_instantiate();

#define vkGetInstanceProcAddr IL_VK_TABLE._vkGetInstanceProcAddr
#define vkCreateInstance IL_VK_TABLE._vkCreateInstance
#define vkDestroyInstance IL_VK_TABLE._vkDestroyInstance
#define vkEnumeratePhysicalDevices IL_VK_TABLE._vkEnumeratePhysicalDevices
#define vkGetPhysicalDeviceFeatures IL_VK_TABLE._vkGetPhysicalDeviceFeatures
#define vkGetPhysicalDeviceProperties IL_VK_TABLE._vkGetPhysicalDeviceProperties
#define vkGetPhysicalDeviceQueueFamilyProperties                               \
  IL_VK_TABLE._vkGetPhysicalDeviceQueueFamilyProperties
#define vkGetPhysicalDeviceMemoryProperties                                    \
  IL_VK_TABLE._vkGetPhysicalDeviceMemoryProperties
#define vkGetDeviceProcAddr IL_VK_TABLE._vkGetDeviceProcAddr
#define vkCreateDevice IL_VK_TABLE._vkCreateDevice
#define vkDestroyDevice IL_VK_TABLE._vkDestroyDevice
#define vkEnumerateDeviceExtensionProperties                                   \
  IL_VK_TABLE._vkEnumerateDeviceExtensionProperties
#define vkGetDeviceQueue IL_VK_TABLE._vkGetDeviceQueue
#define vkQueueSubmit IL_VK_TABLE._vkQueueSubmit
#define vkQueueWaitIdle IL_VK_TABLE._vkQueueWaitIdle
#define vkDeviceWaitIdle IL_VK_TABLE._vkDeviceWaitIdle
#define vkAllocateMemory IL_VK_TABLE._vkAllocateMemory
#define vkFreeMemory IL_VK_TABLE._vkFreeMemory
#define vkMapMemory IL_VK_TABLE._vkMapMemory
#define vkUnmapMemory IL_VK_TABLE._vkUnmapMemory
#define vkBindImageMemory IL_VK_TABLE._vkBindImageMemory
#define vkGetImageMemoryRequirements IL_VK_TABLE._vkGetImageMemoryRequirements
#define vkCreateFence IL_VK_TABLE._vkCreateFence
#define vkDestroyFence IL_VK_TABLE._vkDestroyFence
#define vkResetFences IL_VK_TABLE._vkResetFences
#define vkWaitForFences IL_VK_TABLE._vkWaitForFences
#define vkCreateSemaphore IL_VK_TABLE._vkCreateSemaphore
#define vkDestroySemaphore IL_VK_TABLE._vkDestroySemaphore
#define vkCreateImage IL_VK_TABLE._vkCreateImage
#define vkDestroyImage IL_VK_TABLE._vkDestroyImage
#define vkGetImageSubresourceLayout IL_VK_TABLE._vkGetImageSubresourceLayout
#define vkCreateImageView IL_VK_TABLE._vkCreateImageView
#define vkDestroyImageView IL_VK_TABLE._vkDestroyImageView
#define vkCreateCommandPool IL_VK_TABLE._vkCreateCommandPool
#define vkDestroyCommandPool IL_VK_TABLE._vkDestroyCommandPool
#define vkResetCommandPool IL_VK_TABLE._vkResetCommandPool
#define vkAllocateCommandBuffers IL_VK_TABLE._vkAllocateCommandBuffers
#define vkFreeCommandBuffers IL_VK_TABLE._vkFreeCommandBuffers
#define vkBeginCommandBuffer IL_VK_TABLE._vkBeginCommandBuffer
#define vkEndCommandBuffer IL_VK_TABLE._vkEndCommandBuffer
#define vkResetCommandBuffer IL_VK_TABLE._vkResetCommandBuffer
#define vkCmdCopyImage IL_VK_TABLE._vkCmdCopyImage
#define vkCmdCopyBufferToImage IL_VK_TABLE._vkCmdCopyBufferToImage
#define vkCmdPipelineBarrier IL_VK_TABLE._vkCmdPipelineBarrier
#define vkCreateShaderModule IL_VK_TABLE._vkCreateShaderModule
#define vkDestroyShaderModule IL_VK_TABLE._vkDestroyShaderModule
#define vkDestroyPipeline IL_VK_TABLE._vkDestroyPipeline
#define vkCreatePipelineLayout IL_VK_TABLE._vkCreatePipelineLayout
#define vkDestroyPipelineLayout IL_VK_TABLE._vkDestroyPipelineLayout
#define vkCreateSampler IL_VK_TABLE._vkCreateSampler
#define vkDestroySampler IL_VK_TABLE._vkDestroySampler
#define vkCreateDescriptorSetLayout IL_VK_TABLE._vkCreateDescriptorSetLayout
#define vkDestroyDescriptorSetLayout IL_VK_TABLE._vkDestroyDescriptorSetLayout
#define vkCreateDescriptorPool IL_VK_TABLE._vkCreateDescriptorPool
#define vkDestroyDescriptorPool IL_VK_TABLE._vkDestroyDescriptorPool
#define vkAllocateDescriptorSets IL_VK_TABLE._vkAllocateDescriptorSets
#define vkFreeDescriptorSets IL_VK_TABLE._vkFreeDescriptorSets
#define vkUpdateDescriptorSets IL_VK_TABLE._vkUpdateDescriptorSets
#define vkCmdBindPipeline IL_VK_TABLE._vkCmdBindPipeline
#define vkCmdBindDescriptorSets IL_VK_TABLE._vkCmdBindDescriptorSets
#define vkCmdClearColorImage IL_VK_TABLE._vkCmdClearColorImage
#define vkCreateGraphicsPipelines IL_VK_TABLE._vkCreateGraphicsPipelines
#define vkCreateFramebuffer IL_VK_TABLE._vkCreateFramebuffer
#define vkDestroyFramebuffer IL_VK_TABLE._vkDestroyFramebuffer
#define vkCreateRenderPass IL_VK_TABLE._vkCreateRenderPass
#define vkDestroyRenderPass IL_VK_TABLE._vkDestroyRenderPass
#define vkCmdSetViewport IL_VK_TABLE._vkCmdSetViewport
#define vkCmdSetScissor IL_VK_TABLE._vkCmdSetScissor
#define vkCmdBindIndexBuffer IL_VK_TABLE._vkCmdBindIndexBuffer
#define vkCmdBindVertexBuffers IL_VK_TABLE._vkCmdBindVertexBuffers
#define vkCmdDrawIndexed IL_VK_TABLE._vkCmdDrawIndexed
#define vkCmdBlitImage IL_VK_TABLE._vkCmdBlitImage
#define vkCmdBeginRenderPass IL_VK_TABLE._vkCmdBeginRenderPass
#define vkCmdEndRenderPass IL_VK_TABLE._vkCmdEndRenderPass
#define vkGetPhysicalDeviceFeatures2 IL_VK_TABLE._vkGetPhysicalDeviceFeatures2
#define vkGetPhysicalDeviceProperties2                                         \
  IL_VK_TABLE._vkGetPhysicalDeviceProperties2
#define vkDestroySurfaceKHR IL_VK_TABLE._vkDestroySurfaceKHR
#define vkGetPhysicalDeviceSurfaceSupportKHR                                   \
  IL_VK_TABLE._vkGetPhysicalDeviceSurfaceSupportKHR
#define vkGetPhysicalDeviceSurfaceCapabilitiesKHR                              \
  IL_VK_TABLE._vkGetPhysicalDeviceSurfaceCapabilitiesKHR
#define vkGetPhysicalDeviceSurfaceFormatsKHR                                   \
  IL_VK_TABLE._vkGetPhysicalDeviceSurfaceFormatsKHR
#define vkGetPhysicalDeviceSurfacePresentModesKHR                              \
  IL_VK_TABLE._vkGetPhysicalDeviceSurfacePresentModesKHR
#define vkCreateSwapchainKHR IL_VK_TABLE._vkCreateSwapchainKHR
#define vkDestroySwapchainKHR IL_VK_TABLE._vkDestroySwapchainKHR
#define vkGetSwapchainImagesKHR IL_VK_TABLE._vkGetSwapchainImagesKHR
#define vkAcquireNextImageKHR IL_VK_TABLE._vkAcquireNextImageKHR
#define vkQueuePresentKHR IL_VK_TABLE._vkQueuePresentKHR
#define vkEnumerateInstanceExtensionProperties                                 \
  IL_VK_TABLE._vkEnumerateInstanceExtensionProperties
#define vkEnumerateInstanceLayerProperties                                     \
  IL_VK_TABLE._vkEnumerateInstanceLayerProperties

#ifdef __linux__
#if !defined(IOILIB_NO_DRM)
#define vkGetPhysicalDeviceDisplayPropertiesKHR                                \
  IL_VK_TABLE._vkGetPhysicalDeviceDisplayPropertiesKHR
#define vkGetPhysicalDeviceDisplayPlanePropertiesKHR                           \
  IL_VK_TABLE._vkGetPhysicalDeviceDisplayPlanePropertiesKHR
#define vkGetDisplayPlaneSupportedDisplaysKHR                                  \
  IL_VK_TABLE._vkGetDisplayPlaneSupportedDisplaysKHR
#define vkGetDisplayModePropertiesKHR IL_VK_TABLE._vkGetDisplayModePropertiesKHR
#define vkGetDisplayPlaneCapabilitiesKHR                                       \
  IL_VK_TABLE._vkGetDisplayPlaneCapabilitiesKHR
#define vkCreateDisplayPlaneSurfaceKHR                                         \
  IL_VK_TABLE._vkCreateDisplayPlaneSurfaceKHR
#endif
#endif

VkInstance vk_instantiate();

#ifdef __cplusplus
}
#endif
