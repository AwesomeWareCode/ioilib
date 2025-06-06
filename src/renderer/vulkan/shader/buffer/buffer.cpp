#include "buffer.hpp"
#include "../../../../utils/vma/vk_mem_alloc.hpp"
#include "../../command_pool/command_pool.hpp"
#include "../../setup/vsetup.hpp"
#include <vulkan/vulkan_core.h>
VmaAllocationCreateInfo allocInfo{
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO,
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

  vmaCreateBuffer(mAllocator, &bufferInfo, &allocInfo, &th->mBuffer,
                  &th->mAllocation, nullptr);

  th->mRenderer->command_pool()->alloc_buffers(VK_COMMAND_BUFFER_LEVEL_PRIMARY,
                                               &th->mCommandBuffer, 1);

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
  void *data;
  vmaMapMemory(allocator, mAllocation, &data);
  // vkMapMemory(device, mBufferMemory, 0, size, 0, &data);
  memcpy(data, buf, static_cast<size_t>(size));
  // vkUnmapMemory(device, mBufferMemory);
  vmaUnmapMemory(allocator, mAllocation);
}

// void Buffer::copy_to(Buffer *dstBuffer, VkDeviceSize size) {
//   vkBeginCommandBuffer(mCommandBuffer, &COMMON_COMMAND_BUFFER_BEGIN_INFO);

//   VkBufferCopy copyRegion{
//       .srcOffset = 0,
//       .dstOffset = 0,
//       .size = size,
//   };

//   vkCmdCopyBuffer(mCommandBuffer, this->mBuffer, dstBuffer->mBuffer, 1,
//                   &copyRegion);

//   vkEndCommandBuffer(mCommandBuffer);

//   VkSubmitInfo submitInfo{
//       .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
//       .commandBufferCount = 1,
//       .pCommandBuffers = &mCommandBuffer,
//   };

//   auto graphicsQueue = mRenderer->setup()->graphics_queue();

//   if (vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE) !=
//       VK_SUCCESS) {
//     panic("failed to submit draw command buffer!");
//   }
//   vkQueueWaitIdle(graphicsQueue);
// }

Buffer::~Buffer() {
  auto device = mRenderer->setup()->logical_device();
  auto allocator = mRenderer->allocator();

  mRenderer->command_pool()->free_buffers(&mCommandBuffer, 1);

  vmaFreeMemory(allocator, mAllocation);
  vmaDestroyBuffer(allocator, mBuffer, nullptr);
}