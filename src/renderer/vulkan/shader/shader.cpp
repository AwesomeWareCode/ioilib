#include "shader.hpp"
#include "../setup/vsetup.hpp"
#include "../texture/texture.hpp"
#include "buffer/vertex.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <cstdlib>
#include <glslang_c_shader_types.h>
#include <memory>
#include <optional>
#include <resource_limits_c.h>
#include <vector>
#include <vulkan/vulkan_core.h>

// compile source to spir-v
std::vector<uint32_t> glsl_to_spirv_vulkan(glslang_stage_t stage,
                                           const char *shader_src) {
  const glslang_input_t input = {
      .language = GLSLANG_SOURCE_GLSL,
      .stage = stage,
      .client = GLSLANG_CLIENT_VULKAN,
      .client_version = GLSLANG_TARGET_VULKAN_1_2,
      .target_language = GLSLANG_TARGET_SPV,
      .target_language_version = GLSLANG_TARGET_SPV_1_5,
      .code = shader_src,
      .default_version = 100,
      .default_profile = GLSLANG_NO_PROFILE,
      .force_default_version_and_profile = false,
      .forward_compatible = false,
      .messages = GLSLANG_MSG_DEFAULT_BIT,
      .resource = glslang_default_resource(),
  };

  glslang_shader_t *shader = glslang_shader_create(&input);

  if (!glslang_shader_preprocess(shader, &input)) {
    println("GLSL preprocessing failed\n{}\n{}",
            glslang_shader_get_info_log(shader),
            glslang_shader_get_info_debug_log(shader));
    glslang_shader_delete(shader);
    panic("");
  }

  if (!glslang_shader_parse(shader, &input)) {
    println("GLSL parsing failed\n{}\n{}\n{}",
            glslang_shader_get_info_log(shader),
            glslang_shader_get_info_debug_log(shader),
            glslang_shader_get_preprocessed_code(shader));
    glslang_shader_delete(shader);
    panic("");
  }

  glslang_program_t *program = glslang_program_create();
  glslang_program_add_shader(program, shader);

  if (!glslang_program_link(program, GLSLANG_MSG_SPV_RULES_BIT |
                                         GLSLANG_MSG_VULKAN_RULES_BIT)) {
    println("GLSL linking failed\n{}\n{}\n",
            glslang_program_get_info_log(program),
            glslang_program_get_info_debug_log(program));
    glslang_program_delete(program);
    glslang_shader_delete(shader);
    panic("");
  }

  glslang_program_SPIRV_generate(program, stage);

  struct {
    uint32_t *bytes;
    int size;
  } bin{
      .bytes = NULL,
      .size = 0,
  };

  bin.size = glslang_program_SPIRV_get_size(program);
  bin.bytes = (uint32_t *)malloc(bin.size * sizeof(uint32_t));
  glslang_program_SPIRV_get(program, bin.bytes);

  glslang_program_delete(program);
  glslang_shader_delete(shader);

  return std::vector<uint32_t>(bin.bytes, bin.bytes + bin.size);
}

Shader *VulkanRenderer::load_shader(std::string vertShader,
                                    std::string fragShader) {
  auto vshader = new VulkanShader();

  vshader->vertShader = vertShader;
  vshader->fragShader = fragShader;
  vshader->vertBuffer =
      glsl_to_spirv_vulkan(GLSLANG_STAGE_VERTEX, vertShader.c_str());
  vshader->fragBuffer =
      glsl_to_spirv_vulkan(GLSLANG_STAGE_FRAGMENT, fragShader.c_str());

  auto th = std::shared_ptr<VulkanRenderer>(this);

  vshader->set_renderer(th);

  vshader->desc_setup_frametexture();

  vshader->pipeline_setup(vshader->vertBuffer, vshader->fragBuffer,
                          this->swapchain()->extent(),
                          this->swapchain()->format());

  vshader->mVertexBuffer = new VertexBuffer(
      this,
      {
          Vertex(Vec2(-1.0f, -1.0f), Vec3(1.0f, 0.0f, 0.0f), Vec2(0.0f, 0.0f)),
          Vertex(Vec2(1.0f, -1.0f), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 0.0f)),
          Vertex(Vec2(1.0f, 1.0f), Vec3(0.0f, 0.0f, 1.0f), Vec2(1.0f, 1.0f)),
          Vertex(Vec2(-1.0f, 1.0f), Vec3(1.0f, 1.0f, 1.0f), Vec2(0.0f, 1.0f)),
      });

  return vshader;
}

void VulkanShader::reload() {
  auto device = this->renderer()->setup()->logical_device();

  vkDestroyPipeline(device, mPipeline, nullptr);
  vkDestroyPipelineLayout(device, mPipelineLayout, nullptr);

  vkDestroyShaderModule(device, fragShaderModule, nullptr);
  vkDestroyShaderModule(device, vertShaderModule, nullptr);

  vkDestroyDescriptorPool(device, mDescPool, nullptr);
  mDescSets.clear();
  for (int i = 0; i < mDescLayouts.size(); i++) {
    vkDestroyDescriptorSetLayout(device, mDescLayouts[i], nullptr);
  }

  this->desc_setup_frametexture();

  this->pipeline_setup(this->vertBuffer, this->fragBuffer,
                       this->renderer()->swapchain()->extent(),
                       this->renderer()->swapchain()->format());
}

void VulkanShader::pipeline_setup(std::vector<uint32_t> vertBuffer,
                                  std::vector<uint32_t> fragBuffer,
                                  VkExtent2D extent, VkFormat format) {
  auto device = this->renderer()->setup()->logical_device();

  std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT,
                                               VK_DYNAMIC_STATE_SCISSOR};

  VkPipelineDynamicStateCreateInfo dynamicState{};
  dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
  dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
  dynamicState.pDynamicStates = dynamicStates.data();

  VkShaderModuleCreateInfo vertCreateInfo{
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .codeSize = vertBuffer.size() * sizeof(uint32_t),
      .pCode = vertBuffer.data(),
  };

  VkShaderModuleCreateInfo fragCreateInfo{
      .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .codeSize = fragBuffer.size() * sizeof(uint32_t),
      .pCode = fragBuffer.data(),
  };

  VkShaderModule vertShaderModule = nullptr;
  VkShaderModule fragShaderModule = nullptr;

  if (vkCreateShaderModule(device, &vertCreateInfo, nullptr,
                           &vertShaderModule) != VK_SUCCESS) {
    panic("failed to create vertex shader module!");
  }

  if (vkCreateShaderModule(device, &fragCreateInfo, nullptr,
                           &fragShaderModule) != VK_SUCCESS) {
    panic("failed to create fragment shader module!");
  }

  this->vertShaderModule = vertShaderModule;
  this->fragShaderModule = fragShaderModule;

  VkPipelineShaderStageCreateInfo vertShaderStageInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .stage = VK_SHADER_STAGE_VERTEX_BIT,
      .module = vertShaderModule,
      .pName = "main",
  };

  VkPipelineShaderStageCreateInfo fragShaderStageInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
      .module = fragShaderModule,
      .pName = "main",
  };

  this->mShaderStages[0] = vertShaderStageInfo;
  this->mShaderStages[1] = fragShaderStageInfo;

  auto bindingDesc = Vertex::binding_desc();
  auto attrDesc = Vertex::attr_desc();

  VkPipelineVertexInputStateCreateInfo vertexInputInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
      .vertexBindingDescriptionCount = 1,
      .pVertexBindingDescriptions = &bindingDesc,
      .vertexAttributeDescriptionCount = static_cast<uint32_t>(attrDesc.size()),
      .pVertexAttributeDescriptions = attrDesc.data(),
  };

  VkPipelineInputAssemblyStateCreateInfo inputAssembly{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
      // triangle from every 3 vertices without reuse
      .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
      // load vertices in sequential order
      .primitiveRestartEnable = VK_FALSE,
  };

  VkViewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = (float)extent.width,
      .height = (float)extent.height,
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  // we want to draw the entire region
  VkRect2D scissor{.offset = {0, 0}, .extent = extent};

  VkPipelineViewportStateCreateInfo viewportState{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
      .viewportCount = 1,
      //   .pViewports = &viewport,
      .scissorCount = 1,
      //   .pScissors = &scissor,
  };

  VkPipelineRasterizationStateCreateInfo rasterizer{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
      .depthClampEnable = VK_FALSE,
      .depthBiasEnable = false,
      .rasterizerDiscardEnable = VK_FALSE,
      .polygonMode = VK_POLYGON_MODE_FILL,
      .cullMode = VK_CULL_MODE_BACK_BIT,
      .frontFace = VK_FRONT_FACE_CLOCKWISE,
      .lineWidth = 1.0f,
  };

  // no multisampling
  VkPipelineMultisampleStateCreateInfo multisampling{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
      .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
      .sampleShadingEnable = VK_FALSE,
      .minSampleShading = 1.0f,
      .pSampleMask = nullptr,
      .alphaToCoverageEnable = VK_FALSE,
      .alphaToOneEnable = VK_FALSE,
  };

  VkPipelineColorBlendAttachmentState colorBlendAttachment{
      .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
      .blendEnable = VK_FALSE,
      .srcColorBlendFactor = VK_BLEND_FACTOR_ONE,
      .dstColorBlendFactor = VK_BLEND_FACTOR_ZERO,
      .colorBlendOp = VK_BLEND_OP_ADD,
      .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
      .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
      .alphaBlendOp = VK_BLEND_OP_ADD,
  };

  VkPipelineColorBlendStateCreateInfo colorBlending{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
      .logicOpEnable = VK_FALSE,
      .logicOp = VK_LOGIC_OP_COPY,
      .attachmentCount = 1,
      .pAttachments = &colorBlendAttachment,
      .blendConstants = {
          0.0f,
          0.0f,
          0.0f,
          0.0f,
      }};

  VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
  pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
  pipelineLayoutInfo.setLayoutCount = 1;
  pipelineLayoutInfo.pSetLayouts = &mDescLayouts.at(0);
  pipelineLayoutInfo.pushConstantRangeCount = 0;
  pipelineLayoutInfo.pPushConstantRanges = nullptr;

  if (vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr,
                             &this->mPipelineLayout) != VK_SUCCESS) {
    panic("failed to create pipeline layout!");
  }

  this->mRenderPass = RenderPass::create(this->renderer(), format);

  VkGraphicsPipelineCreateInfo pipelineInfo{
      .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
      .stageCount = 2,
      .pStages = this->mShaderStages,
      .pVertexInputState = &vertexInputInfo,
      .pInputAssemblyState = &inputAssembly,
      .pViewportState = &viewportState,
      .pRasterizationState = &rasterizer,
      .pMultisampleState = &multisampling,
      .pDepthStencilState = nullptr,
      .pColorBlendState = &colorBlending,
      .pDynamicState = &dynamicState,
      .layout = this->mPipelineLayout,
      .renderPass = this->mRenderPass->inner(),
      .subpass = 0,
      .basePipelineHandle = VK_NULL_HANDLE,
      .basePipelineIndex = -1,
  };
  if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo,
                                nullptr, &this->mPipeline) != VK_SUCCESS) {
    panic("failed to create graphics pipeline!");
  }
}

void VulkanShader::desc_setup_frametexture() {
  auto device = this->renderer()->setup()->logical_device();

  VkDescriptorSetLayoutBinding layoutBinding = {
      .binding = 0,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = 1,
      .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
      .pImmutableSamplers = nullptr,
  };

  VkDescriptorSetLayoutCreateInfo descLayoutInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .bindingCount = 1,
      .pBindings = &layoutBinding,
  };

  this->mDescLayouts.resize(MAX_FRAMES_IN_FLIGHT);
  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (vkCreateDescriptorSetLayout(device, &descLayoutInfo, nullptr,
                                    &this->mDescLayouts[i]) != VK_SUCCESS) {
      panic("failed to create descriptor set layout");
    }
  }
  VkDescriptorPoolSize poolSize{
      .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = MAX_FRAMES_IN_FLIGHT,
  };

  VkDescriptorPoolCreateInfo poolCreate{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .maxSets = MAX_FRAMES_IN_FLIGHT,
      .poolSizeCount = 1,
      .pPoolSizes = &poolSize,
  };

  if (vkCreateDescriptorPool(device, &poolCreate, nullptr, &mDescPool) !=
      VK_SUCCESS) {
    panic("failed to create descriptor pool");
  };

  // desc setup

  VkDescriptorSetAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .descriptorPool = mDescPool,
      .descriptorSetCount = MAX_FRAMES_IN_FLIGHT,
      .pSetLayouts = mDescLayouts.data(),
  };

  VkDescriptorSet *descSets = (VkDescriptorSet *)malloc(
      MAX_FRAMES_IN_FLIGHT * sizeof(VkDescriptorSet *));
  if (vkAllocateDescriptorSets(device, &allocInfo, descSets) != VK_SUCCESS) {
    throw std::runtime_error("failed to allocate descriptor sets!");
  }
  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    mDescSets.push_back(descSets[i]);
  }

  for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    auto swapImage =
        reinterpret_cast<VulkanTexture *>(renderer()->mFrametextures.at(i));
    VkDescriptorImageInfo imgInfo{
        .sampler = swapImage->mSampler,
        .imageView = swapImage->mImageView,
        .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
    };

    VkWriteDescriptorSet descWrite{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSets.at(i),
        .dstBinding = 0,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &imgInfo,
    };
    vkUpdateDescriptorSets(device, 1, &descWrite, 0, nullptr);
  }
}

VulkanShader::~VulkanShader() {
  auto device = this->renderer()->setup()->logical_device();

  vkDestroyPipeline(device, mPipeline, nullptr);
  vkDestroyPipelineLayout(device, mPipelineLayout, nullptr);

  vkDestroyShaderModule(device, fragShaderModule, nullptr);
  vkDestroyShaderModule(device, vertShaderModule, nullptr);

  vkDestroyDescriptorPool(device, mDescPool, nullptr);
  for (int i = 0; i < mDescLayouts.size(); i++) {
    vkDestroyDescriptorSetLayout(device, mDescLayouts[i], nullptr);
  }
}
