#include "buffer.hpp"
#include "../../../../utils/vma/vk_mem_alloc.hpp"
#include "../../command_pool/command_pool.hpp"
#include "../../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include <vulkan/vulkan_core.h>

VmaAllocationCreateInfo allocInfo{
    .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT |
             VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO,
    .priority = 0.5f,
};

Buffer *VulkanRenderer::create_buffer(VkDeviceSize size,
                                      VkBufferUsageFlags usage,
                                      VkMemoryPropertyFlags properties) {

  auto device = mSetup->logical_device();

  auto th = new Buffer(this);

  VkBufferCreateInfo bufferInfo{
      .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
      .size = size,
      .usage = usage,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
  };

  VK_CMD(vmaCreateBuffer(mAllocator, &bufferInfo, &allocInfo, &th->buffer,
                         &th->mAllocation, nullptr));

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
  auto allocator = mRenderer->allocator();
  VK_CMD(vmaMapMemory(allocator, mAllocation, &mMappedMemory));
  memcpy(mMappedMemory, buf, static_cast<size_t>(size));
  vmaUnmapMemory(allocator, mAllocation);
}

void Buffer::map_memory(void *data, size_t size) {
  auto allocator = mRenderer->allocator();
  void *_data;
  VK_CMD(vmaMapMemory(allocator, mAllocation, &_data));
  memcpy(data, _data, size);
  vmaUnmapMemory(allocator, mAllocation);
};

Buffer::~Buffer() {
  auto device = mRenderer->setup()->logical_device();
  auto allocator = mRenderer->allocator();
  vmaFlushAllocation(allocator, mAllocation, 0, VK_WHOLE_SIZE);
  vmaInvalidateAllocation(allocator, mAllocation, 0, VK_WHOLE_SIZE);
  // vmaFreeMemory(allocator, mAllocation);
  vmaDestroyBuffer(allocator, buffer, mAllocation);
}
