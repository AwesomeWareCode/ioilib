#pragma once

#include "../../setup/vsetup.hpp"
#include "buffer.hpp"
#include "ioilib/renderer.hpp"
#include <ioilib/types.hpp>
#include <vector>
#include <vulkan/vulkan_core.h>

class VulkanRenderer;

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
class Vertex {
  alignas(16) Vec3 mPos;
  alignas(16) Vec3 mColor;
  alignas(16) Vec2 mTexCoord;

public:
  Vertex(Vec3 pos, Vec3 color, Vec2 texCoord)
      : mPos(pos), mColor(color), mTexCoord(texCoord) {};

  Vec3 pos() { return mPos; }
  Vec3 color() { return mColor; }

  static VkVertexInputBindingDescription binding_desc();

  static std::array<VkVertexInputAttributeDescription, 3> attr_desc();

  bool operator==(const Vertex &rhs) const = delete;

  friend class VulkanTexture;
};

class VertexBuffer {
  VulkanRenderer *mRenderer = nullptr;

  std::vector<Vertex> mVertices;
  std::vector<uint32_t> mIndices;

public:
  Buffer *vertexBuffer = nullptr;
  Buffer *indexBuffer = nullptr;

  VertexBuffer() {};
  VertexBuffer(VulkanRenderer *mRenderer, std::vector<Vertex> vertices,
               std::vector<uint16_t> indices);
  ~VertexBuffer();

  std::vector<Vertex> vertices() { return mVertices; }
  void set_vertices(std::vector<Vertex> *vertices);
  void set_indices(std::vector<uint16_t> *indices);
};