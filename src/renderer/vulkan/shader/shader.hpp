#ifndef VULKAN_SHADER
#define VULKAN_SHADER

#include "../render_pass/render_pass.hpp"
#include "../vulkan.hpp"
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

  friend class VulkanRenderer;

protected:
  VulkanShader() {};

public:
  ~VulkanShader();
};

#endif