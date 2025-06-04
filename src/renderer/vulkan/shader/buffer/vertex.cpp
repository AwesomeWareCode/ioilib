#include "vertex.hpp"
#include "../../setup/vsetup.hpp"
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

const std::vector<uint16_t> indices = {0, 1, 2, 2, 3, 0};
const VkDeviceSize indSize = sizeof(indices[0]) * indices.size();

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

  Buffer *stagingBuffer =
      mRenderer->create_buffer(vertBufSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                               VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  stagingBuffer->update(mRenderer->setup()->logical_device(), vertices.data(),
                        vertBufSize);

  mVertexBuffer = mRenderer->create_buffer(
      vertBufSize,
      VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
      VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

  stagingBuffer->copy_to(mVertexBuffer, vertBufSize);

  // create the indices buffer
  Buffer *stagingBuffer2 =
      mRenderer->create_buffer(indSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                               VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  mIndexBuffer = mRenderer->create_buffer(indSize,
                                          VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                                              VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                                          VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

  stagingBuffer2->update(device, indices.data(), indSize);

  stagingBuffer2->copy_to(mIndexBuffer, indSize);

  delete stagingBuffer;
  delete stagingBuffer2;
}

VertexBuffer::~VertexBuffer() {
  delete mVertexBuffer;
  delete mIndexBuffer;
}
