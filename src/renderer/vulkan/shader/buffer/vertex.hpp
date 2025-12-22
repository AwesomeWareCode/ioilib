#pragma once

#include "buffer.hpp"
#include "ioilib/renderer.hpp"
#include <ioilib/types.hpp>
#include <vulkan/vulkan_core.h>

class VulkanRenderer;

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
class Vertex {
  alignas(16) Vec3 mPos;
  alignas(16) Color mColor;
  alignas(16) Vec2 mTexCoord;

public:
  Vec3 *pos() { return &mPos; }
  Color *color() { return &mColor; }
  Vec2 *tex_coord() { return &mTexCoord; }
  Vertex()
      : mPos(Vec3(0, 0, 0)), mColor(Color::white()), mTexCoord(Vec2(0, 0)) {};

  Vertex(Vec3 pos, Color color, Vec2 texCoord)
      : mPos(pos), mColor(color), mTexCoord(texCoord) {};

  static VkVertexInputBindingDescription binding_desc();
  static std::array<VkVertexInputAttributeDescription, 3> attr_desc();

  bool operator==(const Vertex &rhs) const = delete;

  friend class VulkanTexture;
};

class VertexBuffer {
  VulkanRenderer *mRenderer = nullptr;

public:
  // const Vertex vertices[4096];
  // const uint16_t indices[4096];

  Buffer *vertexBuffer = nullptr;
  Buffer *indexBuffer = nullptr;

  VertexBuffer() {};
  VertexBuffer(VulkanRenderer *mRenderer);
  ~VertexBuffer();

  void set_vertices(Vertex *vertices, size_t count);
  void set_indices(uint16_t *indices, size_t count);
};
