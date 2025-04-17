#ifndef __RENDERER__VULKAN_SHADER
#define __RENDERER__VULKAN_SHADER

#include "../utils/utils.hpp"
#include "ioilib/types.hpp"
#include <memory>
#include <optional>
#include <span>
#include <vector>
#include <vulkan/vulkan_core.h>

class VulkanShader : public Shader {
  VkDevice mDevice;
  VkPipeline mGradientPipeline;
  VkPipelineLayout mPipelineLayout;
  VkDescriptorSetLayout mFrameBufferLayout;

  DescAllocator mDescAllocator;
  std::vector<DescAllocator::PoolSizeRatio> mSizes;
  VkDescriptorSet mFrameBufferDescriptors;

  VulkanShader(VkDevice mDevice, std::optional<VkShaderModule> mod);

  friend class VulkanRenderer;

  std::optional<VkShaderModule> mod;

public:
  ~VulkanShader();
};

#endif