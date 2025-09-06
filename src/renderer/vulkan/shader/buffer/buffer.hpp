#include "../../vulkan.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>
#pragma once

class Buffer {
  VulkanRenderer *mRenderer;
  VmaAllocation mAllocation;
  VkDeviceMemory mBufferMemory;

  void *mMappedMemory;

  Buffer(VulkanRenderer *r) : mRenderer(r) {};

  friend class VulkanRenderer;
  friend class VertexBuffer;

public:
  // Buffer() : mRenderer(nullptr) {};

  ~Buffer();

  void update(VkDevice device, const void *buf, size_t size);
  // void copy_to(Buffer *dstBuffer, VkDeviceSize size);
  VkBuffer buffer;
};