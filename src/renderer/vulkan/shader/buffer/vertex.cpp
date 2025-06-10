#include "vertex.hpp"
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

std::array<VkVertexInputAttributeDescription, 3> Vertex::attr_desc() {
  std::array<VkVertexInputAttributeDescription, 3> attr_desc{};

  attr_desc[0].binding = 0;
  attr_desc[0].location = 0;
  attr_desc[0].format = VK_FORMAT_R32G32_SFLOAT;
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
                           std::vector<Vertex> vertices)
    : mRenderer(mRenderer), mVertices(vertices) {
  auto device = mRenderer->setup()->logical_device();

  // create the vertex buffer.
  VkDeviceSize vertBufSize = sizeof(vertices[0]) * vertices.size();

  mVertexBuffer = mRenderer->create_buffer(
      vertBufSize,
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mVertexBuffer->update(mRenderer->setup()->logical_device(), vertices.data(),
                        vertBufSize);

  // create the indices buffer
  mIndexBuffer = mRenderer->create_buffer(
      indSize,
      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mIndexBuffer->update(device, indices.data(), indSize);
}

VertexBuffer::~VertexBuffer() {
  delete mVertexBuffer;
  delete mIndexBuffer;
}

void VertexBuffer::set_vertices(std::vector<Vertex> vertices) {
  auto device = mRenderer->setup()->logical_device();

  // create the vertex buffer.
  VkDeviceSize vertBufSize = sizeof(vertices[0]) * vertices.size();

  // delete mVertexBuffer;
  // mVertexBuffer = mRenderer->create_buffer(
  //     vertBufSize,
  //     VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
  //     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
  //         VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mVertexBuffer->update(mRenderer->setup()->logical_device(), vertices.data(),
                        vertBufSize);

  // create the indices buffer
  // delete mIndexBuffer;
  // mIndexBuffer = mRenderer->create_buffer(
  //     indSize,
  //     VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
  //     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
  //         VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mIndexBuffer->update(device, indices.data(), indSize);
}