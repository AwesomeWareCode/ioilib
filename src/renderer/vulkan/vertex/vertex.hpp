#pragma once

#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <ioilib/types.hpp>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

// A Vertex is exactly what you think it is.
// Since our engine doesn't do 3D, and we only need it for shaders, we define it
// here.
class Vertex {
  Vec2 mPos;
  Vec3 mColor;

public:
  Vertex(Vec2 pos, Vec3 color) : mPos(pos), mColor(color) {};
  static VkVertexInputBindingDescription binding_desc();

  static std::array<VkVertexInputAttributeDescription, 2> attr_desc();
};

class VertexBuffer {
  std::shared_ptr<VulkanRenderer> mRenderer;
  VkMemoryRequirements mMemoryRequirements;

  VkBuffer mBuffer;
  VkDeviceMemory mMemory;
  VkBufferCreateInfo mBufferInfo;

  std::vector<Vertex *> mVertices;

public:
  VertexBuffer(std::shared_ptr<VulkanRenderer> mRenderer,
               std::vector<Vertex *> vertices);
  ~VertexBuffer();

  void update();

  VkBuffer operator*() { return this->mBuffer; }
};