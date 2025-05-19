#pragma once

#include "../render_pass/render_pass.hpp"
#include "../vulkan.hpp"
#include "buffer/vertex.hpp"
#include <ioilib/types.hpp>
#include <vector>
#include <vulkan/vulkan_core.h>

class VulkanShader : public Shader, public HasVulkanRenderer {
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
  VertexBuffer *mVertexBuffer = nullptr;

  friend class VulkanRenderer;

  VulkanShader() {};
  void pipeline_setup(std::vector<uint32_t> vertBuffer,
                      std::vector<uint32_t> fragBuffer);
  void desc_setup();

public:
  ~VulkanShader();
};
