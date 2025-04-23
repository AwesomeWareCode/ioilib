#include "../shader/shader.hpp"
#include "ioilib/types.hpp"
#include "utils.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

PipelineBuilder::PipelineBuilder() { this->clear(); }

void PipelineBuilder::clear() {
  // clear everything.
  mColorBlendAttachment = {};
  mInputAssembly = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
  mRasterizer = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
  mMultisampling = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
  mDepthStencil = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
  mRenderInfo = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};

  mShaderStages.clear();
}

PipelineBuilder *PipelineBuilder::shader(Shader *s) {
  auto vshader = reinterpret_cast<VulkanShader *>(s);
  mShaderStages.push_back({
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .pNext = NULL,
      .stage = VK_SHADER_STAGE_VERTEX_BIT,
      .module = vshader->mVertexModule,
      .pName = "main",
  });
  mShaderStages.push_back({
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .pNext = NULL,
      .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
      .module = vshader->mFragModule,
      .pName = "main",
  });
  return this;
}

VkPipeline PipelineBuilder::build(VkDevice device,
                                  VkPipelineLayout pipelineLayout) {
  assert((uint32_t)mShaderStages.size() != 0);

  // make viewport state from our stored viewport and scissor.
  // at the moment we wont support multiple viewports or scissors
  VkPipelineViewportStateCreateInfo viewportState = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
      .pNext = nullptr,
      .viewportCount = 1,
      .scissorCount = 1,
  };

  // setup dummy color blending. We arent using transparent objects yet
  // the blending is just "no blend", but we do write to the color attachment
  VkPipelineColorBlendStateCreateInfo colorBlending = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
      .pNext = nullptr,
      .logicOpEnable = VK_FALSE,
      .logicOp = VK_LOGIC_OP_COPY,
      .attachmentCount = 1,
      .pAttachments = &mColorBlendAttachment,
  };

  // completely clear VertexInputStateCreateInfo, as we have no need for it
  VkPipelineVertexInputStateCreateInfo vertexInputInfo = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};

  VkDynamicState state[] = {VK_DYNAMIC_STATE_VIEWPORT,
                            VK_DYNAMIC_STATE_SCISSOR};

  VkPipelineDynamicStateCreateInfo dynamicInfo = {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
      .dynamicStateCount = 2,
      .pDynamicStates = &state[0],
  };

  // Set up all our fields (and any other local variables we made) to create the
  // pipeline.
  VkGraphicsPipelineCreateInfo pipelineInfo = {
      .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
      // connect the renderInfo to the pNext extension mechanism
      .pNext = &mRenderInfo,
      .stageCount = (uint32_t)mShaderStages.size(),
      .pStages = mShaderStages.data(),
      .pVertexInputState = &vertexInputInfo,
      .pInputAssemblyState = &mInputAssembly,
      .pViewportState = &viewportState,
      .pRasterizationState = &mRasterizer,
      .pMultisampleState = &mMultisampling,
      .pDepthStencilState = &mDepthStencil,
      .pColorBlendState = &colorBlending,
      .pDynamicState = &dynamicInfo,
      .layout = pipelineLayout,

  };

  VkPipeline newPipeline;
  if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo,
                                nullptr, &newPipeline) != VK_SUCCESS) {
    throw std::runtime_error("failed to create pipeline");
  }
  return newPipeline;
}

PipelineBuilder *PipelineBuilder::inputAssembly(
    std::function<void(PipelineInputAssemblyBuilder *)> func) {
  PipelineInputAssemblyBuilder builder = {};

  func(&builder);

  mInputAssembly.topology = builder.mTopology;
  mInputAssembly.primitiveRestartEnable = builder.mPrimitiveRestartEnable;

  return this;
};
PipelineBuilder *PipelineBuilder::rasterizer(
    std::function<void(PipelineRasterizationBuilder *)> func) {
  PipelineRasterizationBuilder builder = {};

  func(&builder);

  mRasterizer.depthClampEnable = builder.mDepthClampEnable;
  mRasterizer.rasterizerDiscardEnable = builder.mRasterizerDiscardEnable;
  mRasterizer.polygonMode = builder.mPolygonMode;
  mRasterizer.cullMode = builder.mCullMode;
  mRasterizer.frontFace = builder.mFrontFace;
  mRasterizer.depthBiasEnable = builder.mDepthBiasEnable;
  mRasterizer.depthBiasConstantFactor = builder.mDepthBiasConstantFactor;
  mRasterizer.depthBiasClamp = builder.mDepthBiasClamp;
  mRasterizer.depthBiasSlopeFactor = builder.mDepthBiasConstantFactor;
  mRasterizer.lineWidth = builder.mLineWidth;

  return this;
};
PipelineBuilder *PipelineBuilder::colorBlendAttachment(
    std::function<void(PipelineColorBlendAttachmentBuilder *)> func) {
  PipelineColorBlendAttachmentBuilder builder = {};

  func(&builder);

  mColorBlendAttachment.blendEnable = builder.mBlendEnable;
  mColorBlendAttachment.srcColorBlendFactor = builder.mSrcColorBlendFactor;
  mColorBlendAttachment.dstColorBlendFactor = builder.mDstColorBlendFactor;
  mColorBlendAttachment.colorBlendOp = builder.mColorBlendOp;
  mColorBlendAttachment.srcAlphaBlendFactor = builder.mSrcAlphaBlendFactor;
  mColorBlendAttachment.dstAlphaBlendFactor = builder.mDstAlphaBlendFactor;
  mColorBlendAttachment.alphaBlendOp = builder.mAlphaBlendOp;
  mColorBlendAttachment.colorWriteMask = builder.mColorWriteMask;

  return this;
}
PipelineBuilder *PipelineBuilder::multisampling(
    std::function<void(PipelineMultisampleBuilder *)> func) {
  PipelineMultisampleBuilder builder = {};

  func(&builder);

  mMultisampling.rasterizationSamples = builder.mRasterizationSamples;
  mMultisampling.sampleShadingEnable = builder.mSampleShadingEnable;
  mMultisampling.minSampleShading = builder.mMinSampleShading;
  mMultisampling.pSampleMask = builder.mSampleMask;
  mMultisampling.alphaToCoverageEnable = builder.mAlphaToCoverageEnable;
  mMultisampling.alphaToOneEnable = builder.mAlphaToOneEnable;

  return this;
}
PipelineBuilder *PipelineBuilder::depthStencil(
    std::function<void(PipelineDepthStencilBuilder *)> func) {
  PipelineDepthStencilBuilder builder = {};

  func(&builder);

  mDepthStencil.depthTestEnable = builder.mDepthTestEnable;
  mDepthStencil.depthWriteEnable = builder.mDepthWriteEnable;
  mDepthStencil.depthCompareOp = builder.mDepthCompareOp;
  mDepthStencil.depthBoundsTestEnable = builder.mDepthBoundsTestEnable;
  mDepthStencil.stencilTestEnable = builder.mStencilTestEnable;
  mDepthStencil.front = builder.mFront;
  mDepthStencil.back = builder.mBack;
  mDepthStencil.minDepthBounds = builder.mMinDepthBounds;
  mDepthStencil.maxDepthBounds = builder.mMaxDepthBounds;

  return this;
}
PipelineBuilder *PipelineBuilder::renderInfo(
    std::function<void(PipelineRenderingCreateBuilder *)> func) {
  PipelineRenderingCreateBuilder builder = {};

  func(&builder);

  mRenderInfo.viewMask = builder.mViewMask;

  // for the color attachments, we wanna copy everything into a new space of
  // memory so that we don't have a dangling pointer.
  size_t colorAttachmentCount = builder.mColorAttachments.size();
  mRenderInfo.colorAttachmentCount = colorAttachmentCount;

  mRenderInfo.pColorAttachmentFormats =
      (VkFormat *)malloc(colorAttachmentCount * sizeof(VkFormat));
  memcpy((void *)mRenderInfo.pColorAttachmentFormats,
         builder.mColorAttachments.data(), colorAttachmentCount);

  mRenderInfo.depthAttachmentFormat = builder.mDepthAttachmentFormat;
  mRenderInfo.stencilAttachmentFormat = builder.mStencilAttachmentFormat;

  return this;
}

PipelineBuilder *PipelineBuilder::format(VkFormat format) {
  this->mColorAttachmentformat = format;
  return this;
}

PipelineInputAssemblyBuilder *
PipelineInputAssemblyBuilder::topology(VkPrimitiveTopology val) {
  this->mTopology = val;
  return this;
};
PipelineInputAssemblyBuilder *
PipelineInputAssemblyBuilder::primitiveRestartEnable(bool val) {
  this->mPrimitiveRestartEnable = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::depthClampEnable(bool val) {
  this->mDepthClampEnable = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::rasterizerDiscardEnable(bool val) {
  this->mRasterizerDiscardEnable = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::polygonMode(VkPolygonMode val) {
  this->mPolygonMode = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::cullMode(VkCullModeFlags val) {
  this->mCullMode = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::frontFace(VkFrontFace val) {
  this->mFrontFace = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::depthBiasEnable(bool val) {
  this->mDepthBiasEnable = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::depthBiasConstantFactor(float val) {
  this->mDepthBiasConstantFactor = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::depthBiasClamp(float val) {
  this->mDepthBiasClamp = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::depthBiasSlopeFactor(float val) {
  this->mDepthBiasSlopeFactor = val;
  return this;
};
PipelineRasterizationBuilder *
PipelineRasterizationBuilder::lineWidth(float val) {
  this->mLineWidth = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::blendEnable(bool val) {
  this->mBlendEnable = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::srcColorBlendFactor(VkBlendFactor val) {
  this->mSrcColorBlendFactor = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::dstColorBlendFactor(VkBlendFactor val) {
  this->mDstColorBlendFactor = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::colorBlendOp(VkBlendOp val) {
  this->mColorBlendOp = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::srcAlphaBlendFactor(VkBlendFactor val) {
  this->mSrcAlphaBlendFactor = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::dstAlphaBlendFactor(VkBlendFactor val) {
  this->mDstAlphaBlendFactor = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::alphaBlendOp(VkBlendOp val) {
  this->mAlphaBlendOp = val;
  return this;
};
PipelineColorBlendAttachmentBuilder *
PipelineColorBlendAttachmentBuilder::colorWriteMask(VkColorComponentFlags val) {
  this->mColorWriteMask = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::rasterizationSamples(VkSampleCountFlagBits val) {
  this->mRasterizationSamples = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::sampleShadingEnable(bool val) {
  this->mSampleShadingEnable = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::minSampleShading(float val) {
  this->mMinSampleShading = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::sampleMask(VkSampleMask *val) {
  this->mSampleMask = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::alphaToCoverageEnable(bool val) {
  this->mAlphaToCoverageEnable = val;
  return this;
};
PipelineMultisampleBuilder *
PipelineMultisampleBuilder::alphaToOneEnable(bool val) {
  this->mAlphaToOneEnable = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::depthTestEnable(bool val) {
  this->mDepthTestEnable = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::depthWriteEnable(bool val) {
  this->mDepthWriteEnable = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::depthCompareOp(VkCompareOp val) {
  this->mDepthCompareOp = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::depthBoundsTestEnable(bool val) {
  this->mDepthBoundsTestEnable = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::stencilTestEnable(bool val) {
  this->mStencilTestEnable = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::front(VkStencilOpState val) {
  this->mFront = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::back(VkStencilOpState val) {
  this->mBack = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::minDepthBounds(float val) {
  this->mMinDepthBounds = val;
  return this;
};
PipelineDepthStencilBuilder *
PipelineDepthStencilBuilder::maxDepthBounds(float val) {
  this->mMaxDepthBounds = val;
  return this;
};
PipelineRenderingCreateBuilder *
PipelineRenderingCreateBuilder::viewMask(uint32_t val) {
  this->mViewMask = val;
  return this;
};
PipelineRenderingCreateBuilder *
PipelineRenderingCreateBuilder::colorAttachment(VkFormat val) {
  this->mColorAttachments.push_back(val);
  return this;
};
PipelineRenderingCreateBuilder *
PipelineRenderingCreateBuilder::depthAttachmentFormat(VkFormat val) {
  this->mDepthAttachmentFormat = val;
  return this;
};
PipelineRenderingCreateBuilder *
PipelineRenderingCreateBuilder::stencilAttachmentFormat(VkFormat val) {
  this->mStencilAttachmentFormat = val;
  return this;
};