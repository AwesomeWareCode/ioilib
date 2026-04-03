#pragma once

#include "../../common/vertex.hpp"
#include "buffer.hpp"
#include <ioilib/types.hpp>

class VulkanRenderer;

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
struct Vertex {
  alignas(16) Vec3 pos = Vec3(0, 0, 0);
  alignas(16) Color color = Color::from_rgb(1, 1, 1, 1);
  alignas(16) Vec2 tex_coord = Vec2(0, 0);

public:
  Vertex() {};
  Vertex(Vec3 pos, Color color, Vec2 texCoord) {
    pos = pos;
    color = color;
    tex_coord = texCoord;
  };
  static VkVertexInputBindingDescription binding_desc();
  static std::array<VkVertexInputAttributeDescription, 3> attr_desc();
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
