#include "vertex.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

uint32_t findMemType(uint32_t typeFilter, VkMemoryPropertyFlags properties,
                     VkPhysicalDevice physicalDevice) {
  VkPhysicalDeviceMemoryProperties memProperties;
  vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
  for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
    if (typeFilter & (1 << i)) {
      return i;
    }
  }
  panic("failed to find suitable memory type");
}

VkVertexInputBindingDescription Vertex::binding_desc() {
  VkVertexInputBindingDescription desc{
      .binding = 0,
      .stride = sizeof(Vertex),
      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
  };

  return desc;
}

std::array<VkVertexInputAttributeDescription, 2> Vertex::attr_desc() {
  std::array<VkVertexInputAttributeDescription, 2> attr_desc{};

  attr_desc[0].binding = 0;
  attr_desc[0].location = 0;
  attr_desc[0].format = VK_FORMAT_R32G32_SFLOAT;
  attr_desc[0].offset = offsetof(Vertex, mPos);

  attr_desc[1].binding = 0;
  attr_desc[1].location = 1;
  attr_desc[1].format = VK_FORMAT_R32G32B32_SFLOAT;
  attr_desc[1].offset = offsetof(Vertex, mColor);

  return attr_desc;
}

VertexBuffer::VertexBuffer(std::shared_ptr<VulkanRenderer> mRenderer,
                           std::vector<Vertex *> vertices)
    : mRenderer(mRenderer), mVertices(vertices) {

  // create the actual vertex buffer
  mBufferInfo = {
      .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
      .size = sizeof(*vertices[0]) * vertices.size(),
      .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
  };

  auto device = mRenderer->setup()->logical_device();
  auto physDevice = mRenderer->setup()->physical_device();

  if (vkCreateBuffer(device, &mBufferInfo, nullptr, &mBuffer) != VK_SUCCESS) {
    panic("failed to create vertex buffer");
  }

  // assign memory to said buffer.

  vkGetBufferMemoryRequirements(device, mBuffer, &mMemoryRequirements);
  uint32_t memTypeIndex = findMemType(mMemoryRequirements.memoryTypeBits,
                                      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                      physDevice);

  VkMemoryAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
      .allocationSize = mMemoryRequirements.size,
      .memoryTypeIndex = memTypeIndex,
  };

  if (vkAllocateMemory(device, &allocInfo, nullptr, &mMemory) != VK_SUCCESS) {
    panic("failed to allocate vertex buffer memory");
  }

  if (vkBindBufferMemory(device, mBuffer, mMemory, 0) != VK_SUCCESS) {
    panic("failed to bind vertex buffer memory");
  }
}

VertexBuffer::~VertexBuffer() {
  auto device = mRenderer->setup()->logical_device();

  vkFreeMemory(device, mMemory, nullptr);
  vkDestroyBuffer(device, mBuffer, nullptr);
}

void VertexBuffer::update() {
  auto device = mRenderer->setup()->logical_device();

  std::vector<Vertex> derefd;

  for (int i = 0; i < mVertices.size(); i++) {
    derefd.push_back(*mVertices[i]);
  }

  auto data = derefd.data();

  if (vkMapMemory(device, mMemory, 0, mBufferInfo.size, 0, (void **)&data) !=
      VK_SUCCESS) {
    panic("failed to map memory");
  };

  memcpy(data, mMemory, sizeof(Vertex));

  // vkFlushMappedMemoryRanges(device, mBufferInfo.size, 0);

  vkUnmapMemory(device, mMemory);
}