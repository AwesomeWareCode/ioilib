#include "shader.hpp"
#include "../setup/vsetup.hpp"
#include "../texture/texture.hpp"
#include "buffer/vertex.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <glslang_c_shader_types.h>
#include <mutex>
#include <resource_limits_c.h>
#include <vector>
#include <vulkan/vulkan_core.h>

std::mutex procInitLock;
bool procInited = false;

// compile source to spir-v
shader_data __glsl_to_spirv_vulkan(glslang_stage_t stage,
                                   const char *shader_src) {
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

  shader_data bin{
      .bytes = NULL,
      .size = 0,
  };

  bin.size = glslang_program_SPIRV_get_size(program);
  bin.bytes = (uint32_t *)malloc(bin.size * sizeof(uint32_t));
  glslang_program_SPIRV_get(program, bin.bytes);

  glslang_program_delete(program);
  glslang_shader_delete(shader);

  return bin;
}

Shader *VulkanRenderer::shader_from_builder(class ShaderBuilder &builder) {
  return VulkanShader::from_builder(this, builder);
}

Shader *VulkanShader::from_builder(VulkanRenderer *r,
                                   class ShaderBuilder &builder) {
  auto vshader = new VulkanShader();

  assert(!builder.mVertShader.empty());
  assert(!builder.mFragShader.empty());
  vshader->set_renderer(r);

  std::vector<frametexture_data> data = {};
  for (auto _ft : r->mFrametextures) {
    auto ft = reinterpret_cast<VulkanTexture *>(_ft);
    data.push_back({ft->mImage, ft->mSampler, ft->mImageView});
  }

  auto swapchain = r->swapchain();
  vshader->mRS = rs_VulkanShader_new(
      builder.mVertShader.c_str(), builder.mFragShader.c_str(),
      r->setup()->rs(), swapchain->extent(), swapchain->format(), data.data());

  vshader->mVertexBuffer = new VertexBuffer(r);

  return vshader;
}
void VulkanShader::reload() {
  std::vector<frametexture_data> data = {};
  for (auto _ft : renderer()->mFrametextures) {
    auto ft = reinterpret_cast<VulkanTexture *>(_ft);
    data.push_back({ft->mImage, ft->mSampler, ft->mImageView});
  }

  auto swapchain = renderer()->swapchain();
  rs_VulkanShader_reload(this->mRS, this->renderer()->setup()->rs(),
                         swapchain->extent(), swapchain->format(), data.data());
}

/*void VulkanShader::reload() {
  this->destroy();

  this->desc_setup();

  auto swapchain = this->renderer()->swapchain();
  this->pipeline_setup(this->vertBuffer, this->fragBuffer, swapchain->extent(),
                       swapchain->format());
                       }*/

/*void VulkanShader::pipeline_setup(std::vector<uint32_t> vertBuffer,
                                  std::vector<uint32_t> fragBuffer,
                                  VkExtent2D extent, VkFormat format) {

}

void VulkanShader::desc_setup() {

}

void VulkanShader::destroy() {
  auto device = this->renderer()->setup()->logical_device();

  vkDestroyPipeline(device, mPipeline, nullptr);
  vkDestroyPipelineLayout(device, mPipelineLayout, nullptr);

  vkDestroyDescriptorPool(device, mDescPool, nullptr);
  for (int i = 0; i < mDescLayouts.size(); i++) {
    vkDestroyDescriptorSetLayout(device, mDescLayouts[i], nullptr);
  }
}
VulkanShader::VulkanShader() {}

VulkanShader::~VulkanShader() { this->destroy(); }
*/
