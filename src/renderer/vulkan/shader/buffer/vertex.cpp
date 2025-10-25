#include "vertex.hpp"
#include "../../setup/vsetup.hpp"
#include <array>
#include <cstdint>
#include <cstring>
#include <vulkan/vulkan_core.h>

extern "C" {
VkVertexInputBindingDescription vertex_binding_desc() {
  VkVertexInputBindingDescription desc{
      .binding = 0,
      .stride = sizeof(Vertex),
      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
  };

  return desc;
}

void vertex_attr_desc(VkVertexInputAttributeDescription *a,
                      VkVertexInputAttributeDescription *b,
                      VkVertexInputAttributeDescription *c) {
  std::array<VkVertexInputAttributeDescription, 3> attr_desc{};

  a->binding = 0;
  a->location = 0;
  a->format = VK_FORMAT_R32G32B32_SFLOAT;
  a->offset = offsetof(Vertex, mPos);

  b->binding = 0;
  b->location = 1;
  b->format = VK_FORMAT_R32G32B32_SFLOAT;
  b->offset = offsetof(Vertex, mColor);

  c->binding = 0;
  c->location = 2;
  c->format = VK_FORMAT_R32G32_SFLOAT;
  c->offset = offsetof(Vertex, mTexCoord);
}
}

VertexBuffer::VertexBuffer(VulkanRenderer *renderer) : mRenderer(renderer) {

  VkDeviceSize vertBufSize = sizeof(Vertex) * 16384 * 4;

  vertexBuffer = mRenderer->create_buffer(
      vertBufSize,
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  auto indSize = sizeof(uint16_t) * 16384;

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

void VertexBuffer::set_vertices(Vertex *vertices, size_t count) {
  auto rend = mRenderer;
  auto setup = rend->setup();
  auto device = setup->logical_device();
  auto allocator = mRenderer->allocator();

  VkDeviceSize vertBufSize = sizeof(Vertex) * count;

  vertexBuffer->update(device, vertices, vertBufSize);
}

void VertexBuffer::set_indices(uint16_t *indices, size_t count) {
  auto rend = mRenderer;
  auto setup = rend->setup();
  auto device = setup->logical_device();
  auto allocator = mRenderer->allocator();

  auto indSize = sizeof(uint16_t) * count;

  indexBuffer->update(device, indices, indSize);
};
