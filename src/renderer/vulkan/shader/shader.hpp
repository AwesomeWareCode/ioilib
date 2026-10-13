#pragma once

#include "../vulkan.hpp"
#include "../vulkan_functions.h"
#include "buffer/uniform.hpp"
#include "buffer/vertex.hpp"
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <string>
#include <unordered_map>
#include <vector>

class VulkanShader : public Shader, public HasVulkanRenderer {
  std::string vertShader;
  std::string fragShader;

  std::vector<uint32_t> vertBuffer;
  std::vector<uint32_t> fragBuffer;

  VkPipelineLayout mPipelineLayout = VK_NULL_HANDLE;
  VkPipeline mPipeline = VK_NULL_HANDLE;

  std::vector<VkDescriptorSetLayout> mDescLayouts;
  VkDescriptorPool mDescPool = VK_NULL_HANDLE;
  std::vector<VkDescriptorSet> mDescSets;

  VkRenderPass mRenderPass = VK_NULL_HANDLE;

  VkShaderModule mShaderModule = VK_NULL_HANDLE;

  Matrix mProjMatrix = {1.0, 0.0, 0.0, 0.0, // 1. column
                        0.0, 1.0, 0.0, 0.0, // 2. column
                        0.0, 0.0, 1.0, 0.0, // 3. column
                        0.0, 0.0, 0.0, 1.0};

  VkShaderModule vertShaderModule = VK_NULL_HANDLE;
  VkShaderModule fragShaderModule = VK_NULL_HANDLE;
  VkPipelineShaderStageCreateInfo mShaderStages[2] = {{}, {}};
  VertexBuffer *mVertexBuffer;
  UniformBuffer *mProjMatrixBuffer;
  // one per frame in flight, since update() rewrites it every frame.
  UniformBuffer *mUniformBuffers[MAX_FRAMES_IN_FLIGHT] = {};

  struct ExtraBinding {
    VkDescriptorSetLayoutBinding layout;
    VkDescriptorPoolSize pool_size;
    VkWriteDescriptorSet writeSet;
  };
  std::vector<ExtraBinding> mExtraBindings;

  friend class VulkanRenderer;
  friend class VulkanTexture;

  VulkanShader();

  VertexBuffer *vertex_buffer() { return mVertexBuffer; }
  UniformBuffer *proj_buffer() { return mProjMatrixBuffer; }
  UniformBuffer *uniform_buffer(uint32_t frame) {
    return mUniformBuffers[frame];
  }
  void pipeline_setup(std::vector<uint32_t> vertBuffer,
                      std::vector<uint32_t> fragBuffer, VkExtent2D extent,
                      VkFormat format);
  void desc_setup();
  // void desc_setup_texture(VulkanTexture *texture);
  void reload();
  void destroy();

public:
  ~VulkanShader();
};
