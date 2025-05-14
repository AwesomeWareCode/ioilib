#include "vertex.hpp"
#include "../memory/memory.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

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
                           std::vector<Vertex> vertices)
    : mRenderer(mRenderer), mVertices(vertices) {
  VkDeviceSize bufSize = sizeof(vertices[0]) * vertices.size();

  mBuffer = mRenderer->create_buffer(bufSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                                     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                         VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mBuffer->update(mRenderer->setup()->logical_device(), vertices.data(),
                  bufSize);
}

VertexBuffer::~VertexBuffer() {
  auto device = mRenderer->setup()->logical_device();
}
