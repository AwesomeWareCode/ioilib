#pragma once

#include "../../common/vertex.hpp"
#include "buffer.hpp"
#include <ioilib/types.hpp>

class VulkanRenderer;

class Vertex : public VertexBase {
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
