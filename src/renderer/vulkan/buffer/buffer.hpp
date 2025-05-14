#include "../vulkan.hpp"
#include <memory>
#pragma once

class Buffer : public HasVulkanRenderer {

  std::shared_ptr<VulkanRenderer> mRenderer;
  VkBuffer mBuffer;
  VkDeviceMemory mBufferMemory;

  Buffer(std::shared_ptr<VulkanRenderer> r, VkBuffer buffer,
         VkDeviceMemory bufferMemory)
      : mRenderer(r), mBuffer(buffer), mBufferMemory(bufferMemory) {};

  friend class VulkanRenderer;

public:
  void update(VkDevice device, void *buf, size_t size);
  ~Buffer();

  VkBuffer inner() { return this->mBuffer; }
};