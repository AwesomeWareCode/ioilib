#include "vertex.hpp"
#include <cstdint>
#include <cstring>
#include <print>
#include <vector>
#include <vulkan/vulkan_core.h>
#include <array>

VkVertexInputBindingDescription Vertex::binding_desc() {
  VkVertexInputBindingDescription desc{
      .binding = 0,
      .stride = sizeof(Vertex),
      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
  };

  return desc;
}

std::array<VkVertexInputAttributeDescription, 3> Vertex::attr_desc() {
  std::array<VkVertexInputAttributeDescription, 3> attr_desc{};

  attr_desc[0].binding = 0;
  attr_desc[0].location = 0;
  attr_desc[0].format = VK_FORMAT_R32G32B32_SFLOAT;
  attr_desc[0].offset = offsetof(Vertex, mPos);

  attr_desc[1].binding = 0;
  attr_desc[1].location = 1;
  attr_desc[1].format = VK_FORMAT_R32G32B32_SFLOAT;
  attr_desc[1].offset = offsetof(Vertex, mColor);

  attr_desc[2].binding = 0;
  attr_desc[2].location = 2;
  attr_desc[2].format = VK_FORMAT_R32G32_SFLOAT;
  attr_desc[2].offset = offsetof(Vertex, mTexCoord);

  return attr_desc;
}

VertexBuffer::VertexBuffer(VulkanRenderer *mRenderer,
                           std::vector<Vertex> vertices,
                           std::vector<uint16_t> indices)
    : mRenderer(mRenderer), mVertices(vertices) {

  VkDeviceSize vertBufSize = sizeof(Vertex) * 16384 * 4;

  vertexBuffer = mRenderer->create_buffer(
      vertBufSize,
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  auto indSize = sizeof(uint16_t) * 16384 * 4;

  indexBuffer = mRenderer->create_buffer(
      indSize,
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
}

VertexBuffer::~VertexBuffer() {
  delete vertexBuffer;
  delete indexBuffer;
}

void VertexBuffer::set_vertices(std::vector<Vertex> *vertices) {
  auto rend = mRenderer;
  auto setup = rend->setup();
  auto device = setup->logical_device();
  auto allocator = mRenderer->allocator();

  VkDeviceSize vertBufSize = sizeof(Vertex) * vertices->size();

  vertexBuffer->update(mRenderer->setup()->logical_device(), vertices->data(),
                       vertBufSize);
}

void VertexBuffer::set_indices(std::vector<uint16_t> *indices) {
  auto rend = mRenderer;
  auto setup = rend->setup();
  auto device = setup->logical_device();
  auto allocator = mRenderer->allocator();

  auto indSize = sizeof(uint16_t) * indices->size();

  indexBuffer->update(device, indices->data(), indSize);
};
