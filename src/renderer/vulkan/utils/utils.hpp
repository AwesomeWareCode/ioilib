#ifndef __VULKAN_UTILS_HPP
#define __VULKAN_UTILS_HPP

#include <functional>
#include <ioilib/types.hpp>
#include <memory>
#include <span>
#include <vector>
#include <vulkan/vulkan_core.h>

class DescLayoutBuilder {
  std::vector<VkDescriptorSetLayoutBinding> bindings;

public:
  DescLayoutBuilder();

  /// Add a layout binding to the builder.
  DescLayoutBuilder *bind(uint32_t binding, VkDescriptorType type);

  /// Build the layout from all the layout bindings.
  VkDescriptorSetLayout build(VkDevice device, VkShaderStageFlags shaderStages,
                              void *pNext = nullptr,
                              VkDescriptorSetLayoutCreateFlags flags = 0);
  friend class VulkanRenderer;
};

class DescAllocator {
public:
  struct PoolSizeRatio {
    VkDescriptorType type;
    float ratio;
  };

  VkDescriptorPool pool;

  void init_pool(VkDevice device, uint32_t maxSets,
                 std::span<PoolSizeRatio> poolRatios);
  void clear_descriptors(VkDevice device);
  void destroy_pool(VkDevice device);

  VkDescriptorSet allocate(VkDevice device, VkDescriptorSetLayout layout);
};

class PipelineInputAssemblyBuilder {

  VkPrimitiveTopology mTopology;
  bool mPrimitiveRestartEnable;
  friend class PipelineBuilder;

public:
  PipelineInputAssemblyBuilder *topology(VkPrimitiveTopology);
  PipelineInputAssemblyBuilder *primitiveRestartEnable(bool);
};

class PipelineRasterizationBuilder {
  bool mDepthClampEnable;
  bool mRasterizerDiscardEnable;
  VkPolygonMode mPolygonMode;
  VkCullModeFlags mCullMode;
  VkFrontFace mFrontFace;
  bool mDepthBiasEnable;
  float mDepthBiasConstantFactor;
  float mDepthBiasClamp;
  float mDepthBiasSlopeFactor;
  float mLineWidth;
  friend class PipelineBuilder;

public:
  PipelineRasterizationBuilder *depthClampEnable(bool);
  PipelineRasterizationBuilder *rasterizerDiscardEnable(bool);
  PipelineRasterizationBuilder *polygonMode(VkPolygonMode);
  PipelineRasterizationBuilder *cullMode(VkCullModeFlags);
  PipelineRasterizationBuilder *frontFace(VkFrontFace);
  PipelineRasterizationBuilder *depthBiasEnable(bool);
  PipelineRasterizationBuilder *depthBiasConstantFactor(float);
  PipelineRasterizationBuilder *depthBiasClamp(float);
  PipelineRasterizationBuilder *depthBiasSlopeFactor(float);
  PipelineRasterizationBuilder *lineWidth(float);
};

class PipelineColorBlendAttachmentBuilder {
private:
  bool mBlendEnable;
  VkBlendFactor mSrcColorBlendFactor;
  VkBlendFactor mDstColorBlendFactor;
  VkBlendOp mColorBlendOp;
  VkBlendFactor mSrcAlphaBlendFactor;
  VkBlendFactor mDstAlphaBlendFactor;
  VkBlendOp mAlphaBlendOp;
  VkColorComponentFlags mColorWriteMask;
  friend class PipelineBuilder;

public:
  PipelineColorBlendAttachmentBuilder *blendEnable(bool);
  PipelineColorBlendAttachmentBuilder *srcColorBlendFactor(VkBlendFactor);
  PipelineColorBlendAttachmentBuilder *dstColorBlendFactor(VkBlendFactor);
  PipelineColorBlendAttachmentBuilder *colorBlendOp(VkBlendOp);
  PipelineColorBlendAttachmentBuilder *srcAlphaBlendFactor(VkBlendFactor);
  PipelineColorBlendAttachmentBuilder *dstAlphaBlendFactor(VkBlendFactor);
  PipelineColorBlendAttachmentBuilder *alphaBlendOp(VkBlendOp);
  PipelineColorBlendAttachmentBuilder *colorWriteMask(VkColorComponentFlags);
};

class PipelineMultisampleBuilder {
  VkSampleCountFlagBits mRasterizationSamples;
  bool mSampleShadingEnable;
  float mMinSampleShading;
  const VkSampleMask *mSampleMask;
  bool mAlphaToCoverageEnable;
  bool mAlphaToOneEnable;
  friend class PipelineBuilder;

public:
  PipelineMultisampleBuilder *rasterizationSamples(VkSampleCountFlagBits);
  PipelineMultisampleBuilder *sampleShadingEnable(bool);
  PipelineMultisampleBuilder *minSampleShading(float);
  PipelineMultisampleBuilder *sampleMask(VkSampleMask *);
  PipelineMultisampleBuilder *alphaToCoverageEnable(bool);
  PipelineMultisampleBuilder *alphaToOneEnable(bool);
};

class PipelineDepthStencilBuilder {
  bool mDepthTestEnable;
  bool mDepthWriteEnable;
  VkCompareOp mDepthCompareOp;
  bool mDepthBoundsTestEnable;
  bool mStencilTestEnable;
  VkStencilOpState mFront;
  VkStencilOpState mBack;
  float mMinDepthBounds;
  float mMaxDepthBounds;
  friend class PipelineBuilder;

public:
  PipelineDepthStencilBuilder *depthTestEnable(bool);
  PipelineDepthStencilBuilder *depthWriteEnable(bool);
  PipelineDepthStencilBuilder *depthCompareOp(VkCompareOp);
  PipelineDepthStencilBuilder *depthBoundsTestEnable(bool);
  PipelineDepthStencilBuilder *stencilTestEnable(bool);
  PipelineDepthStencilBuilder *front(VkStencilOpState);
  PipelineDepthStencilBuilder *back(VkStencilOpState);
  PipelineDepthStencilBuilder *minDepthBounds(float);
  PipelineDepthStencilBuilder *maxDepthBounds(float);
};

class PipelineRenderingCreateBuilder {
  uint32_t mViewMask;
  std::vector<VkFormat> mColorAttachments;
  VkFormat mDepthAttachmentFormat;
  VkFormat mStencilAttachmentFormat;
  friend class PipelineBuilder;

public:
  PipelineRenderingCreateBuilder *viewMask(uint32_t);
  PipelineRenderingCreateBuilder *colorAttachment(VkFormat);
  PipelineRenderingCreateBuilder *depthAttachmentFormat(VkFormat);
  PipelineRenderingCreateBuilder *stencilAttachmentFormat(VkFormat);
};

class PipelineBuilder {
private:
  VkPipelineInputAssemblyStateCreateInfo mInputAssembly;
  VkPipelineRasterizationStateCreateInfo mRasterizer;
  VkPipelineColorBlendAttachmentState mColorBlendAttachment;
  VkPipelineMultisampleStateCreateInfo mMultisampling;
  VkPipelineDepthStencilStateCreateInfo mDepthStencil;
  VkPipelineRenderingCreateInfo mRenderInfo;
  VkFormat mColorAttachmentformat;

  std::vector<VkPipelineShaderStageCreateInfo> mShaderStages;

public:
  PipelineBuilder();
  void clear();

  PipelineBuilder *format(VkFormat);

  PipelineBuilder *shader(Shader *);
  PipelineBuilder *
      inputAssembly(std::function<void(PipelineInputAssemblyBuilder *)>);
  PipelineBuilder *
      rasterizer(std::function<void(PipelineRasterizationBuilder *)>);
  PipelineBuilder *colorBlendAttachment(
      std::function<void(PipelineColorBlendAttachmentBuilder *)>);
  PipelineBuilder *
      multisampling(std::function<void(PipelineMultisampleBuilder *)>);
  PipelineBuilder *
      depthStencil(std::function<void(PipelineDepthStencilBuilder *)>);
  PipelineBuilder *
      renderInfo(std::function<void(PipelineRenderingCreateBuilder *)>);

  VkPipeline build(VkDevice device, VkPipelineLayout pipelineLayout);
};

#endif