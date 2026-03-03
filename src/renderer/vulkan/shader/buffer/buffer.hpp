#include "../../vulkan.hpp"
#include "../../vulkan_functions.h"
#include <memory>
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

  VmaAllocation allocation() { return mAllocation; }
  VkDeviceMemory device_memory() { return mBufferMemory; }
  ~Buffer();

  void update(VkDevice device, const void *buf, size_t size);
  void map_memory(void *data, size_t size);
  VkBuffer buffer;
};
