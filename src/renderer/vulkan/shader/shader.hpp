#pragma once

#include "../render_pass/render_pass.hpp"
#include "../vulkan.hpp"
#include "buffer/vertex.hpp"
#include <ioilib/types.hpp>
#include <vulkan/vulkan_core.h>

class VulkanShader : public Shader, public HasVulkanRenderer {
  VkPipelineLayout mPipelineLayout;
  VkPipeline mPipeline;

  RenderPass *mRenderPass;

  VkShaderModule mShaderModule;

  VkShaderModule vertShaderModule;
  VkShaderModule fragShaderModule;
  VkPipelineShaderStageCreateInfo mShaderStages[2];
  VertexBuffer *mVertexBuffer;

  friend class VulkanRenderer;

protected:
  VulkanShader() {};

public:
  ~VulkanShader();
};
