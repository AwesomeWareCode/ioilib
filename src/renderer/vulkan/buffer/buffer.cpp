#include "buffer.hpp"
#include "../command_pool/command_pool.hpp"
#include "../memory/memory.hpp"
#include "../setup/vsetup.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>

Buffer *VulkanRenderer::create_buffer(VkDeviceSize size,
                                      VkBufferUsageFlags usage,
                                      VkMemoryPropertyFlags properties) {
  VkBuffer buffer;
  VkDeviceMemory bufferMemory;

  VkBufferCreateInfo bufferInfo{
      .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
      .size = size,
      .usage = usage,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
  };

  auto device = mSetup->logical_device();

  if (vkCreateBuffer(device, &bufferInfo, &gAllocator, &buffer) != VK_SUCCESS) {
    throw std::runtime_error("failed to create buffer!");
  }

  VkMemoryRequirements memRequirements;
  vkGetBufferMemoryRequirements(device, buffer, &memRequirements);

  VkMemoryAllocateInfo allocInfo{};
  allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  allocInfo.allocationSize = memRequirements.size;
  allocInfo.memoryTypeIndex =
      find_mem_type(memRequirements.memoryTypeBits, properties);

  if (vkAllocateMemory(device, &allocInfo, &gAllocator, &bufferMemory) !=
      VK_SUCCESS) {
    throw std::runtime_error("failed to allocate buffer memory!");
  }

  vkBindBufferMemory(device, buffer, bufferMemory, 0);

  auto th =
      new Buffer(std::shared_ptr<VulkanRenderer>(this), buffer, bufferMemory);

  th->mRenderer->command_pool()->alloc_buffers(VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                               &th->cmdBuffer, 1);

  return th;
};

uint32_t VulkanRenderer::find_mem_type(uint32_t typeFilter,
                                       VkMemoryPropertyFlags properties) {
  VkPhysicalDeviceMemoryProperties memProperties;
  vkGetPhysicalDeviceMemoryProperties(setup()->physical_device(),
                                      &memProperties);
  for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
    if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags &
                                    properties) == properties) {
      return i;
    }
  }
  panic("failed to find suitable memory type");
};

void Buffer::update(VkDevice device, const void *buf, size_t size) {
  void *data;
  vkMapMemory(device, mBufferMemory, 0, size, 0, &data);
  memcpy(data, buf, static_cast<size_t>(size));
  vkUnmapMemory(device, mBufferMemory);
}

void Buffer::copy_to(Buffer *dstBuffer, VkDeviceSize size) {
  vkBeginCommandBuffer(cmdBuffer, &COMMON_COMMAND_BUFFER_BEGIN_INFO);

  VkBufferCopy copyRegion{
      .srcOffset = 0,
      .dstOffset = 0,
      .size = size,
  };

  vkCmdCopyBuffer(cmdBuffer, this->mBuffer, dstBuffer->mBuffer, 1, &copyRegion);

  vkEndCommandBuffer(cmdBuffer);

  VkSubmitInfo submitInfo{
      .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
      .commandBufferCount = 1,
      .pCommandBuffers = &cmdBuffer,
  };

  auto graphicsQueue = mRenderer->setup()->graphics_queue();

  if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE) !=
      VK_SUCCESS) {
    panic("failed to submit draw command buffer!");
  }
  vkQueueWaitIdle(graphicsQueue);
}

Buffer::~Buffer() {
  auto device = mRenderer->setup()->logical_device();

  vkDestroyBuffer(device, mBuffer, &gAllocator);
  vkFreeMemory(device, mBufferMemory, &gAllocator);
}