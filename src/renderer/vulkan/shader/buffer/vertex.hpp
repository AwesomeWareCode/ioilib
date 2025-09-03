#pragma once

#include "../../setup/vsetup.hpp"
#include "buffer.hpp"
#include "ioilib/renderer.hpp"
#include <ioilib/types.hpp>
#include <vector>
#include <vulkan/vulkan_core.h>

const std::vector<uint16_t> indices = {0, 1, 2, 2, 3, 0};
const VkDeviceSize indSize = sizeof(indices[0]) * indices.size();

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

  bool operator==(const Vertex &rhs) const = delete;

  friend class VulkanTexture;
};

class VertexBuffer {
  VulkanRenderer *mRenderer = nullptr;

  Buffer *mVertexBuffer = nullptr;
  Buffer *mIndexBuffer = nullptr;

  std::vector<Vertex> mVertices;
  std::vector<uint32_t> mIndices;

public:
  VertexBuffer(VulkanRenderer *mRenderer, std::vector<Vertex> vertices);
  ~VertexBuffer();

  Buffer *vertex_buffer() { return this->mVertexBuffer; }
  Buffer *indice_buffer() { return this->mIndexBuffer; }

  std::vector<Vertex> vertices() { return mVertices; }
  void set_vertices(std::vector<Vertex> *vertices);
};