#pragma once

#include "../render_pass/render_pass.hpp"
#include "../vulkan.hpp"
#include "buffer/vertex.hpp"
#include <ioilib/types.hpp>
#include <vulkan/vulkan_core.h>

class VulkanShader : public Shader, public HasVulkanRenderer {
  VkPipelineLayout mPipelineLayout = nullptr;
  VkPipeline mPipeline = nullptr;

  RenderPass *mRenderPass = nullptr;

  VkShaderModule mShaderModule = nullptr;

  VkShaderModule vertShaderModule = nullptr;
  VkShaderModule fragShaderModule = nullptr;
  VkPipelineShaderStageCreateInfo mShaderStages[2] = {{}, {}};
  VertexBuffer *mVertexBuffer = nullptr;

  friend class VulkanRenderer;

  VulkanShader() {};

public:
  ~VulkanShader();
};
