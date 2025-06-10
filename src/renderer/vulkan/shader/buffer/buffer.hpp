#include "../../vulkan.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>
#pragma once

class Buffer {
  VulkanRenderer *mRenderer;
  VkBuffer mBuffer;
  VmaAllocation mAllocation;
  VkDeviceMemory mBufferMemory;
  VkCommandBuffer mCommandBuffer;

  void *mMappedMemory;

  Buffer(VulkanRenderer *r) : mRenderer(r) {};

  friend class VulkanRenderer;

public:
  // Buffer() : mRenderer(nullptr) {};

  ~Buffer();

  void update(VkDevice device, const void *buf, size_t size);
  // void copy_to(Buffer *dstBuffer, VkDeviceSize size);

  VkBuffer inner() { return this->mBuffer; }
};