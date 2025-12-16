#pragma once

#include "../../setup/vsetup.hpp"
#include "buffer.hpp"
#include <ioilib/renderer.hpp>
#include <ioilib/shader.hpp>

class UniformBuffer {
  VulkanRenderer *mRenderer;
  std::vector<Variable> mVariables;

  Buffer *mBuffer;
  VkDeviceSize mSize = 0;
  uint8_t *mMappedMemory = nullptr;
  VkVertexInputBindingDescription mBindingDesc;
  std::vector<VkVertexInputAttributeDescription> mAttrDescs;

public:
  UniformBuffer(VulkanRenderer *renderer, std::vector<Variable> vars);
  ~UniformBuffer();

  void update();
  const VkDeviceSize size() { return mSize; }
  const VkBuffer buffer() {
    if (mBuffer == nullptr) {
      return nullptr;
    } else {
      return mBuffer->buffer;
    }
  }

  VkVertexInputBindingDescription binding_desc();
  std::vector<VkVertexInputAttributeDescription> attr_desc();
};
