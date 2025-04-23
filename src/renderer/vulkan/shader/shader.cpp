#include "shader.hpp"
#include "../renderer/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

Shader *VulkanRenderer::load_shader(std::vector<uint32_t> vertBuffer,
                                    std::vector<uint32_t> fragBuffer) {
  size_t vertSize = vertBuffer.size() * sizeof(uint32_t);
  size_t fragSize = fragBuffer.size() * sizeof(uint32_t);

  // create new shader module, using the buffers given
  VkShaderModuleCreateInfo vertCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .pNext = nullptr,

      // codeSize has to be in bytes, so multply the ints in the buffer by size
      // of int to know the real size of the buffer
      .codeSize = vertSize,
      .pCode = vertBuffer.data(),
  };
  VkShaderModuleCreateInfo fragCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .pNext = nullptr,

      // codeSize has to be in bytes, so multply the ints in the buffer by size
      // of int to know the real size of the buffer
      .codeSize = fragSize,
      .pCode = fragBuffer.data(),
  };

  // try to create the shader.
  VkShaderModule vertShaderModule;
  VkShaderModule fragShaderModule;
  if (vkCreateShaderModule(mDevice, &fragCreateInfo, nullptr,
                           &fragShaderModule) != VK_SUCCESS) {
    throw std::runtime_error("failure creating fragment shader module!\n");
  }
  if (vkCreateShaderModule(mDevice, &vertCreateInfo, nullptr,
                           &vertShaderModule) != VK_SUCCESS) {
    throw std::runtime_error("failure creating vertex shader module!\n");
  }

  return new VulkanShader(mDevice, vertShaderModule, fragShaderModule,
                          mFrameBuffer);
}

void VulkanRenderer::begin_shader_mode(Shader *shader) {
  auto vshader = reinterpret_cast<VulkanShader *>(shader);
  auto cmd = cur_frame().mCommandBuffer;

  // update the descriptor sets
  VkDescriptorImageInfo imgInfo = (VkDescriptorImageInfo){
      .imageView = mFrameBuffer->mImageView,
      .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

  VkWriteDescriptorSet framebufferWrite = {
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .pNext = nullptr,
      .dstSet = vshader->mFrameBufferDescriptors,
      .dstBinding = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
      .pImageInfo = &imgInfo,
  };

  vkUpdateDescriptorSets(mDevice, 1, &framebufferWrite, 0, nullptr);

  VkRenderingAttachmentInfo colorAttachment = (VkRenderingAttachmentInfo){
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .pNext = nullptr,

      .imageView = mFrameBuffer->mImageView,
      .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD,
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
  };

  VkRenderingInfo renderInfo{
      .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
      .pNext = nullptr,
      .renderArea = VkRect2D{VkOffset2D{0, 0}, mDrawExtent},
      .layerCount = 1,
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachment,
      .pDepthAttachment = nullptr,
      .pStencilAttachment = nullptr,
  };
  vkCmdBeginRendering(cmd, &renderInfo);

  // bind the graphics pipeline
  vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, vshader->mPipeline);

  VkViewport viewport = {
      .x = 0,
      .y = 0,
      .width = (float)mDrawExtent.width,
      .height = (float)mDrawExtent.height,
      .minDepth = 0.f,
      .maxDepth = 1.f,
  };

  vkCmdSetViewport(cmd, 0, 1, &viewport);

  VkRect2D scissor = {
      .offset =
          {
              .x = 0,
              .y = 0,
          },
      .extent =
          {
              .width = mDrawExtent.width,
              .height = mDrawExtent.height,
          },
  };

  vkCmdSetScissor(cmd, 0, 1, &scissor);

  this->mShader = shader;
};

VulkanShader::VulkanShader(VkDevice device, VkShaderModule vertexModule,
                           VkShaderModule fragModule, Texture *fb)
    : mDevice(device), mVertexModule(vertexModule), mFragModule(fragModule) {

  // Initialize the descriptor pool.
  mSizes = {
      (DescAllocator::PoolSizeRatio){VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1},
  };

  mDescAllocator.init_pool(device, 10, mSizes);

  mFrameBufferLayout = DescLayoutBuilder()
                           .bind(0, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE)
                           ->build(device, VK_SHADER_STAGE_COMPUTE_BIT);

  mFrameBufferDescriptors = mDescAllocator.allocate(device, mFrameBufferLayout);

  VkPipelineLayoutCreateInfo pipelineLayout{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
      .pNext = nullptr,
      .setLayoutCount = 1,
      .pSetLayouts = &mFrameBufferLayout,
  };

  vkCreatePipelineLayout(mDevice, &pipelineLayout, nullptr,
                         &this->mPipelineLayout);

  this->mPipelineBuilder.clear();

  mPipeline =
      this->mPipelineBuilder.shader(this)
          ->inputAssembly([&](PipelineInputAssemblyBuilder *inputAssembly) {
            inputAssembly->topology(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST)
                ->primitiveRestartEnable(false);
          })
          ->rasterizer([&](PipelineRasterizationBuilder *inputRasterizer) {
            inputRasterizer->depthClampEnable(false)
                ->rasterizerDiscardEnable(false)
                ->polygonMode(VK_POLYGON_MODE_FILL)
                ->lineWidth(1.0f)
                ->cullMode(VK_CULL_MODE_NONE)
                ->frontFace(VK_FRONT_FACE_CLOCKWISE)
                ->depthBiasEnable(false)
                ->depthBiasConstantFactor(false)
                ->depthBiasClamp(1.0f)
                ->depthBiasSlopeFactor(1.0f);
          })
          ->multisampling([&](PipelineMultisampleBuilder *inputMultiSampling) {
            inputMultiSampling
                ->sampleShadingEnable(false)
                // multisampling defaulted to no multisampling (1 sample per
                // pixel)
                ->rasterizationSamples(VK_SAMPLE_COUNT_1_BIT)
                ->minSampleShading(1.0f)
                ->sampleMask(nullptr)
                // no alpha to coverage either
                ->alphaToCoverageEnable(false)
                ->alphaToOneEnable(false);
          })
          ->colorBlendAttachment(
              [&](PipelineColorBlendAttachmentBuilder *inputBlend) {
                inputBlend
                    ->colorWriteMask(
                        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT)
                    // no blending
                    ->blendEnable(false);
              })

          ->depthStencil([&](PipelineDepthStencilBuilder *inputDepth) {
            inputDepth->depthTestEnable(false)
                ->depthWriteEnable(false)
                ->depthCompareOp(VK_COMPARE_OP_NEVER)
                ->depthBoundsTestEnable(false)
                ->stencilTestEnable(false)
                ->front({})
                ->back({})
                ->minDepthBounds(0.0f)
                ->maxDepthBounds(1.0f);
          })
          ->format((VkFormat)fb->format())
          ->build(device, this->mPipelineLayout);
};
VulkanShader::~VulkanShader() {

  vkDestroyShaderModule(mDevice, this->mVertexModule, nullptr);
  vkDestroyShaderModule(mDevice, this->mFragModule, nullptr);

  vkDestroyPipelineLayout(mDevice, this->mPipelineLayout, nullptr);
  vkDestroyPipeline(mDevice, this->mPipeline, nullptr);

  mDescAllocator.destroy_pool(mDevice);

  vkDestroyDescriptorSetLayout(mDevice, mFrameBufferLayout, nullptr);
}

void VulkanRenderer::end_shader_mode() {
  if (mShader == NULL) {
    return;
  }

  auto cmd = cur_frame().mCommandBuffer;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  vkCmdDraw(cmd, 3, 1, 0, 0);

  vkCmdEndRendering(cmd);

  vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS,
                          vshader->mPipelineLayout, 0, 1,
                          &vshader->mFrameBufferDescriptors, 0, nullptr);
}
