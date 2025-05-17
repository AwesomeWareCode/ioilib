#pragma once

#include "buffer.hpp"
#include <ioilib/types.hpp>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

class VulkanRenderer;

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
class Vertex {
  alignas(16) Vec2 mPos;
  alignas(16) Vec3 mColor;
  alignas(16) Vec2 mTexCoord;

public:
  Vertex(Vec2 pos, Vec3 color, Vec2 texCoord)
      : mPos(pos), mColor(color), mTexCoord(texCoord) {};

  Vec2 pos() { return mPos; }
  Vec3 color() { return mColor; }

  static VkVertexInputBindingDescription binding_desc();

  static std::array<VkVertexInputAttributeDescription, 3> attr_desc();
};

class VertexBuffer {
  std::shared_ptr<VulkanRenderer> mRenderer;

  Buffer *mVertexBuffer;
  Buffer *mIndexBuffer;

  std::vector<Vertex> mVertices;
  std::vector<uint32_t> mIndices;

public:
  VertexBuffer(std::shared_ptr<VulkanRenderer> mRenderer,
               std::vector<Vertex> vertices);
  ~VertexBuffer();

  const Buffer *vertex_buffer() { return this->mVertexBuffer; }
  const Buffer *indice_buffer() { return this->mIndexBuffer; }

  std::vector<Vertex> vertices() { return mVertices; }
};