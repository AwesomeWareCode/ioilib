#include "shader.hpp"
#include "../setup/vsetup.hpp"
#include "../texture/texture.hpp"
#include "../vulkan_functions.h"
#include "buffer/vertex.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "vulkan/vulkan_core.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <glslang_c_shader_types.h>
#include <resource_limits_c.h>
#include <vector>

// compile source to spir-v
static std::vector<uint32_t> glsl_to_spirv_vulkan(glslang_stage_t stage,
                                                  const char *shader_src) {
  glslang_initialize_process();

  const glslang_input_t input = {
      .language = GLSLANG_SOURCE_GLSL,
      .stage = stage,
      .client = GLSLANG_CLIENT_VULKAN,
      .client_version = GLSLANG_TARGET_VULKAN_1_0,
      .target_language = GLSLANG_TARGET_SPV,
      .target_language_version = GLSLANG_TARGET_SPV_1_0,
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

  auto vec = std::vector<uint32_t>(bin.bytes, bin.bytes + bin.size);
  free(bin.bytes);

  return vec;
}

Shader *VulkanRenderer::shader_from_builder(class ShaderBuilder *builder) {
  auto vshader = new VulkanShader();

  assert(!builder->mVertShader.empty());
  assert(!builder->mFragShader.empty());

  vshader->vertShader = builder->mVertShader;
  vshader->fragShader = builder->mFragShader;

  uint32_t i = 2;
  for (auto var : builder->mVariables) {
    if (var.type() == Variable::Type::Texture) {
      VulkanTexture *vtex =
          reinterpret_cast<VulkanTexture *>(*var.value().texture);
      VkDescriptorImageInfo *imgInfo = new VkDescriptorImageInfo{
          .sampler = vtex->mSampler,
          .imageView = vtex->mImageView,
          .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
      };
      vshader->mExtraBindings.push_back(
          {.layout =
               VkDescriptorSetLayoutBinding{
                   .binding = i,
                   .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                   .descriptorCount = 1,
                   .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
                   .pImmutableSamplers = nullptr,
               },
           .pool_size =
               VkDescriptorPoolSize{
                   .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                   .descriptorCount = MAX_FRAMES_IN_FLIGHT,
               },
           .writeSet = VkWriteDescriptorSet{
               .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
               .dstSet = NULL,
               .dstBinding = i,
               .dstArrayElement = 0,
               .descriptorCount = 1,
               .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
               .pImageInfo = imgInfo,
           }});

      i += 1;
    }
  }

  for (auto &uniformBuffer : vshader->mUniformBuffers) {
    uniformBuffer = new UniformBuffer(this, builder->mVariables);
  }
  vshader->mProjMatrixBuffer = new UniformBuffer(this, vshader->mProjMatrix);

  vshader->vertBuffer =
      glsl_to_spirv_vulkan(GLSLANG_STAGE_VERTEX, builder->mVertShader.c_str());
  vshader->fragBuffer = glsl_to_spirv_vulkan(GLSLANG_STAGE_FRAGMENT,
                                             builder->mFragShader.c_str());

  vshader->set_renderer(this);

  vshader->desc_setup();

  auto swapchain = this->swapchain();
  vshader->pipeline_setup(vshader->vertBuffer, vshader->fragBuffer,
                          swapchain->extent(), swapchain->format());

  vshader->mVertexBuffer = new VertexBuffer(this);

  return vshader;
}

void VulkanShader::reload() {
  this->destroy();

  this->desc_setup();

  auto swapchain = this->renderer()->swapchain();
  this->pipeline_setup(this->vertBuffer, this->fragBuffer, swapchain->extent(),
                       swapchain->format());
}

void VulkanShader::pipeline_setup(std::vector<uint32_t> vertBuffer,
                                  std::vector<uint32_t> fragBuffer,
                                  VkExtent2D extent, VkFormat format) {
  auto device = this->renderer()->setup()->logical_device();

  if (mRenderPass) {
    vkDestroyRenderPass(device, mRenderPass, nullptr);
  }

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

  VK_CMD(vkCreateShaderModule(device, &vertCreateInfo, nullptr,
                              &this->vertShaderModule));

  VK_CMD(vkCreateShaderModule(device, &fragCreateInfo, nullptr,
                              &this->fragShaderModule));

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

  std::vector<VkVertexInputBindingDescription> binding_descs;
  std::vector<VkVertexInputAttributeDescription> attr_descs;

  binding_descs.push_back(Vertex::binding_desc());
  // binding_descs.push_back(mUniformBuffer->binding_desc());

  auto vattrs = Vertex::attr_desc();
  attr_descs.insert(attr_descs.end(), vattrs.begin(), vattrs.end());

  VkPipelineVertexInputStateCreateInfo vertexInputInfo{
      .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
      .vertexBindingDescriptionCount = (uint32_t)binding_descs.size(),
      .pVertexBindingDescriptions = binding_descs.data(),
      .vertexAttributeDescriptionCount = (uint32_t)(attr_descs.size()),
      .pVertexAttributeDescriptions = attr_descs.data(),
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
      .rasterizerDiscardEnable = VK_FALSE,
      .polygonMode = VK_POLYGON_MODE_FILL,
      .cullMode = VK_CULL_MODE_NONE,
      .frontFace = VK_FRONT_FACE_CLOCKWISE,
      .depthBiasEnable = false,
      .lineWidth = 10.0f,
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
      .blendEnable = VK_TRUE,
      .srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA,
      .dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
      .colorBlendOp = VK_BLEND_OP_ADD,
      .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
      .dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
      .alphaBlendOp = VK_BLEND_OP_ADD,
      .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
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
  pipelineLayoutInfo.setLayoutCount = MAX_FRAMES_IN_FLIGHT;
  pipelineLayoutInfo.pSetLayouts = mDescLayouts.data();
  pipelineLayoutInfo.pushConstantRangeCount = 0;
  pipelineLayoutInfo.pPushConstantRanges = nullptr;

  VK_CMD(vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr,
                                &this->mPipelineLayout));

  VkAttachmentDescription colorAttachment{
      .format = format,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE, // we want the rendered contents
                                               // to be readable later.

      .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE,

      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
      .finalLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

  // We only want to do one subpass, post-processing shit is done by the shader.
  VkAttachmentReference colorAttachmentRef{
      .attachment = 0,
      .layout = VK_IMAGE_LAYOUT_GENERAL,
  };

  VkSubpassDescription subpass{
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachmentRef,
  };

  VkSubpassDependency dependency{};
  dependency.srcSubpass = VK_SUBPASS_CONTENTS_INLINE;
  dependency.dstSubpass = 0;
  dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  dependency.srcAccessMask = 0;
  dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
  dependency.dependencyFlags = 0;

  /* create render pass if we don't have dynamic rendering  */
  VkPipelineRenderingCreateInfo inf;
  if (!this->renderer()->mPFNvkCmdBeginRenderingKHR) {
    VkRenderPassCreateInfo renderPassInfo{
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &colorAttachment,
        .subpassCount = 1,
        .pSubpasses = &subpass,
        .dependencyCount = 1,
        .pDependencies = &dependency,
    };

    VK_CMD(vkCreateRenderPass(device, &renderPassInfo, nullptr, &mRenderPass));
  } else {
    inf = VkPipelineRenderingCreateInfo{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .pNext = nullptr,
        .viewMask = 0,
        .colorAttachmentCount = 1,
        .pColorAttachmentFormats = &format,
        .depthAttachmentFormat = VK_FORMAT_UNDEFINED,
        .stencilAttachmentFormat = VK_FORMAT_UNDEFINED,
    };
  }

  VkGraphicsPipelineCreateInfo pipelineInfo{
      .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
      .pNext = this->renderer()->mPFNvkCmdBeginRenderingKHR ? &inf : nullptr,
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
      .renderPass = this->mRenderPass,
      .subpass = 0,
      .basePipelineHandle = VK_NULL_HANDLE,
      .basePipelineIndex = -1,
  };
  VK_CMD(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineInfo,
                                   nullptr, &this->mPipeline));

  vkDestroyShaderModule(device, fragShaderModule, nullptr);
  vkDestroyShaderModule(device, vertShaderModule, nullptr);
}

void VulkanShader::desc_setup() {
  auto device = this->renderer()->setup()->logical_device();

  std::vector<VkDescriptorSetLayoutBinding> bindings = {

      VkDescriptorSetLayoutBinding{
          .binding = 0,
          .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
          .descriptorCount = 1,
          .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
          .pImmutableSamplers = nullptr,
      },
      VkDescriptorSetLayoutBinding{
          .binding = 1,
          .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
          .descriptorCount = 1,
          .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
          .pImmutableSamplers = nullptr,
      },
      VkDescriptorSetLayoutBinding{
          .binding = 2,
          .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
          .descriptorCount = 1,
          .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
          .pImmutableSamplers = nullptr,
      },
  };

  for (auto binding : mExtraBindings) {
    bindings.push_back(binding.layout);
  }

  VkDescriptorSetLayoutCreateInfo descLayoutInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .bindingCount = (uint32_t)bindings.size(),
      .pBindings = bindings.data(),
  };

  mDescLayouts.resize(MAX_FRAMES_IN_FLIGHT);
  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    VK_CMD(vkCreateDescriptorSetLayout(device, &descLayoutInfo, nullptr,
                                       &mDescLayouts[i]));
  }

  std::vector<VkDescriptorPoolSize> pool_sizes = {
      VkDescriptorPoolSize{
          .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
          .descriptorCount = MAX_FRAMES_IN_FLIGHT,
      },
      VkDescriptorPoolSize{
          .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
          .descriptorCount = MAX_FRAMES_IN_FLIGHT,
      },
      VkDescriptorPoolSize{
          .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
          .descriptorCount = MAX_FRAMES_IN_FLIGHT,
      },
  };

  for (auto binding : mExtraBindings) {
    pool_sizes.push_back(binding.pool_size);
  }

  VkDescriptorPoolCreateInfo poolCreate{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .maxSets = MAX_FRAMES_IN_FLIGHT,
      .poolSizeCount = (uint32_t)pool_sizes.size(),
      .pPoolSizes = pool_sizes.data(),
  };

  VK_CMD(vkCreateDescriptorPool(device, &poolCreate, nullptr, &mDescPool));

  VkDescriptorSetAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .descriptorPool = mDescPool,
      .descriptorSetCount = MAX_FRAMES_IN_FLIGHT,
      .pSetLayouts = mDescLayouts.data(),
  };

  mDescSets.resize(MAX_FRAMES_IN_FLIGHT);

  VK_CMD(vkAllocateDescriptorSets(device, &allocInfo, mDescSets.data()));

  for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    auto swapImage =
        reinterpret_cast<VulkanTexture *>(renderer()->mFrametextures[i]);
    VkDescriptorImageInfo imgInfo{
        .sampler = swapImage->mSampler,
        .imageView = swapImage->mImageView,
        .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
    };
    VkDescriptorBufferInfo matInfo{
        .buffer = mProjMatrixBuffer->buffer(),
        .offset = 0,
        .range = mProjMatrixBuffer->size(),
    };
    VkDescriptorBufferInfo bufInfo{
        .buffer = mUniformBuffers[i]->buffer(),
        .offset = 0,
        .range = mUniformBuffers[i]->size(),
    };

    std::vector<VkWriteDescriptorSet> descWrite = {
        VkWriteDescriptorSet{
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = mDescSets[i],
            .dstBinding = 0,
            .dstArrayElement = 0,
            .descriptorCount = 1,
            .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .pImageInfo = &imgInfo,
        },
    };

    if (mUniformBuffers[i]->buffer()) {
      descWrite.push_back(VkWriteDescriptorSet{
          .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
          .dstSet = mDescSets[i],
          .dstBinding = 1,
          .dstArrayElement = 0,
          .descriptorCount = 1,
          .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
          .pBufferInfo = &bufInfo,
      });
    }
    descWrite.push_back(VkWriteDescriptorSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSets[i],
        .dstBinding = 2,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .pBufferInfo = &matInfo,
    });

    mUniformBuffers[i]->update();

    mProjMatrixBuffer->write((uint8_t *)&mProjMatrix, sizeof(Matrix));

    for (auto binding : mExtraBindings) {
      binding.writeSet.dstSet = mDescSets[i];
      descWrite.push_back(binding.writeSet);
    }

    vkUpdateDescriptorSets(device, descWrite.size(), descWrite.data(), 0,
                           nullptr);
  }
}

void VulkanShader::destroy() {
  auto device = this->renderer()->setup()->logical_device();

  vkDestroyPipeline(device, mPipeline, nullptr);
  vkDestroyPipelineLayout(device, mPipelineLayout, nullptr);

  vkDestroyDescriptorPool(device, mDescPool, nullptr);
  // vkDestroyDescriptorSetLayout(device, mDescLayoutVertex, nullptr);
  // vkDestroyDescriptorSetLayout(device, mDescLayoutUniform, nullptr);
  // vkDestroyRenderPass(device, mRenderPass, nullptr);
}
VulkanShader::VulkanShader() {}

VulkanShader::~VulkanShader() { this->destroy(); }
