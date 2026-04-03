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

  VkPipelineLayout mPipelineLayout = nullptr;
  VkPipeline mPipeline = nullptr;

  std::vector<VkDescriptorSetLayout> mDescLayouts;
  VkDescriptorPool mDescPool = nullptr;
  std::vector<VkDescriptorSet> mDescSets;

  VkRenderPass mRenderPass = nullptr;

  VkShaderModule mShaderModule = nullptr;

  Matrix mProjMatrix = {1.0, 0.0, 0.0, 0.0, // 1. column
                        0.0, 1.0, 0.0, 0.0, // 2. column
                        0.0, 0.0, 1.0, 0.0, // 3. column
                        0.0, 0.0, 0.0, 1.0};

  VkShaderModule vertShaderModule = nullptr;
  VkShaderModule fragShaderModule = nullptr;
  VkPipelineShaderStageCreateInfo mShaderStages[2] = {{}, {}};
  VertexBuffer *mVertexBuffer;
  UniformBuffer *mProjMatrixBuffer;
  UniformBuffer *mUniformBuffer;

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
  UniformBuffer *uniform_buffer() { return mUniformBuffer; }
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
