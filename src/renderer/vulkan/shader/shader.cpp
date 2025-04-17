#include "shader.hpp"
#include "../renderer/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstddef>
#include <memory>
#include <vulkan/vulkan_core.h>

Shader *VulkanRenderer::load_shader(std::vector<uint32_t> buffer) {
  // create a new shader module, using the buffer we loaded
  VkShaderModuleCreateInfo createInfo = {};
  createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
  createInfo.pNext = nullptr;

  // codeSize has to be in bytes, so multply the ints in the buffer by size of
  // int to know the real size of the buffer
  createInfo.codeSize = buffer.size() * sizeof(uint32_t);
  createInfo.pCode = (const uint32_t *)buffer.data();

  // try to create the shader.
  VkShaderModule shaderModule;
  if (vkCreateShaderModule(mDevice, &createInfo, nullptr, &shaderModule) !=
      VK_SUCCESS) {
    // failures are silent, we just return something that doesn't work.
    printf("failure creating shader module!\n");
    return new VulkanShader(mDevice, {});
  }

  return new VulkanShader(mDevice, shaderModule);
}

void VulkanRenderer::begin_shader_mode(Shader *shader) {
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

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

  this->mShader = shader;
};

VulkanShader::VulkanShader(VkDevice device, std::optional<VkShaderModule> mod)
    : mDevice(device), mod(mod) {

  // Initialize the descriptor pool.
  mSizes = {
      (DescAllocator::PoolSizeRatio){VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1},
  };

  mDescAllocator.init_pool(mDevice, 10, mSizes);

  mFrameBufferLayout = DescLayoutBuilder()
                           .bind(0, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE)
                           .build(mDevice, VK_SHADER_STAGE_COMPUTE_BIT);

  mFrameBufferDescriptors =
      mDescAllocator.allocate(mDevice, mFrameBufferLayout);

  // create a new pipeline layout
  VkPipelineLayoutCreateInfo computeLayout{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
      .pNext = nullptr,
      .setLayoutCount = 1,
      .pSetLayouts = &mFrameBufferLayout,
  };

  vkCreatePipelineLayout(mDevice, &computeLayout, nullptr,
                         &this->mPipelineLayout);

  if (!this->mod.has_value()) {
    printf("VulkanShader module has no value!\n");
  }

  // create the shader stage pipeline
  VkComputePipelineCreateInfo computePipelineCreateInfo{
      .sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
      .pNext = nullptr,
      .stage =
          (VkPipelineShaderStageCreateInfo){
              .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
              .pNext = nullptr,
              .stage = VK_SHADER_STAGE_COMPUTE_BIT,
              .module = this->mod.value(),
              .pName = "main",
          },
      .layout = this->mPipelineLayout,
  };

  vkCreateComputePipelines(mDevice, VK_NULL_HANDLE, 1,
                           &computePipelineCreateInfo, nullptr,
                           &this->mGradientPipeline);
};
VulkanShader::~VulkanShader() {

  vkDestroyPipelineLayout(mDevice, this->mPipelineLayout, nullptr);
  vkDestroyPipeline(mDevice, this->mGradientPipeline, nullptr);

  mDescAllocator.destroy_pool(mDevice);

  vkDestroyDescriptorSetLayout(mDevice, mFrameBufferLayout, nullptr);
}

void VulkanRenderer::end_shader_mode() {
  if (mShader == NULL) {
    return;
  }

  auto cmd = cur_frame().mCommandBuffer;
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  // bind the gradient drawing compute pipeline
  vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE,
                    vshader->mGradientPipeline);

  // bind the descriptor set containing the draw image for the compute
  // pipeline
  vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE,
                          vshader->mPipelineLayout, 0, 1,
                          &vshader->mFrameBufferDescriptors, 0, nullptr);

  // execute the compute pipeline dispatch. We are using 16x16 workgroup size
  // so we need to divide by it
  vkCmdDispatch(cmd, std::ceil(mWindow->width() / 16.0),
                std::ceil(mWindow->height() / 16.0), 1);
}
