#pragma once

#include "../vulkan.hpp"
#include "buffer/vertex.hpp"
#include "render_pass/render_pass.hpp"
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <string>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan_core.h>

class VulkanShader : public Shader, public HasVulkanRenderer {
  std::string vertShader;
  std::string fragShader;
  std::unordered_map<std::string, Variable> mVariables;
  Variable mVariablesRaw[256];

  std::vector<uint32_t> vertBuffer;
  std::vector<uint32_t> fragBuffer;

  VkPipelineLayout mPipelineLayout = nullptr;
  VkPipeline mPipeline = nullptr;

  std::vector<VkDescriptorSetLayout> mDescLayouts;
  VkDescriptorPool mDescPool = nullptr;
  std::vector<VkDescriptorSet> mDescSets;

  RenderPass *mRenderPass = nullptr;

  VkShaderModule mShaderModule = nullptr;

  VkShaderModule vertShaderModule = nullptr;
  VkShaderModule fragShaderModule = nullptr;
  VkPipelineShaderStageCreateInfo mShaderStages[2] = {{}, {}};
  VertexBuffer *mVertexBuffer;

  friend class VulkanRenderer;
  friend class VulkanTexture;

  VulkanShader();

  VertexBuffer *vertex_buffer() { return mVertexBuffer; }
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
