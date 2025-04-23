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
  VkPipeline mPipeline;
  VkPipelineLayout mPipelineLayout;
  VkDescriptorSetLayout mFrameBufferLayout;
  PipelineBuilder mPipelineBuilder;

  DescAllocator mDescAllocator;
  std::vector<DescAllocator::PoolSizeRatio> mSizes;
  VkDescriptorSet mFrameBufferDescriptors;

  VulkanShader(VkDevice mDevice, VkShaderModule vertexModule,
               VkShaderModule fragModule, Texture *fb);

  friend class VulkanRenderer;

  friend class PipelineBuilder;

  VkShaderModule mVertexModule;
  VkShaderModule mFragModule;

public:
  ~VulkanShader();
};

#endif