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

  void update() {
    auto device = mRenderer->setup()->logical_device();

    std::vector<Vertex> derefd;

    for (int i = 0; i < mVertices.size(); i++) {
      derefd.push_back(*mVertices[i]);
    }

    auto data = derefd.data();

    if (vkMapMemory(device, mMemory, 0, mBufferInfo.size, 0, (void **)&data) !=
        VK_SUCCESS) {
      panic("failed to map memory");
    };

    memcpy(data, mMemory, sizeof(Vertex));

    vkUnmapMemory(device, mMemory);
  }

  VkBuffer operator*() { return this->mBuffer; }
};