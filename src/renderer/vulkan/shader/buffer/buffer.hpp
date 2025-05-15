#include "../../vulkan.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>
#pragma once

class Buffer {
  std::shared_ptr<VulkanRenderer> mRenderer;
  VkBuffer mBuffer;
  VmaAllocation mAllocation;
  VkDeviceMemory mBufferMemory;
  VkCommandBuffer mCommandBuffer;

  Buffer(std::shared_ptr<VulkanRenderer> r) : mRenderer(r) {};

  friend class VulkanRenderer;

public:
  ~Buffer();

  void update(VkDevice device, const void *buf, size_t size);
  void copy_to(Buffer *dstBuffer, VkDeviceSize size);

  VkBuffer inner() { return this->mBuffer; }
};