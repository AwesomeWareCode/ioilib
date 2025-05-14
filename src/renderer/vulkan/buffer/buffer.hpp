#include "../vulkan.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>
#pragma once

class Buffer {
  std::shared_ptr<VulkanRenderer> mRenderer;
  VkBuffer mBuffer;
  VkDeviceMemory mBufferMemory;
  VkCommandBuffer cmdBuffer;

  Buffer(std::shared_ptr<VulkanRenderer> r, VkBuffer buffer,
         VkDeviceMemory bufferMemory)
      : mRenderer(r), mBuffer(buffer), mBufferMemory(bufferMemory) {};

  friend class VulkanRenderer;

public:
  ~Buffer();

  void update(VkDevice device, const void *buf, size_t size);
  void copy_to(Buffer *dstBuffer, VkDeviceSize size);

  VkBuffer inner() { return this->mBuffer; }
};