#ifdef IOILIB_WEB
#include "wgpu.hpp"

#include <cstdint>
#include <glslang_c_shader_types.h>
#include <resource_limits_c.h>

extern "C" {

il_wgpu_texture *
texture_options_get_texture(const Renderer::TextureOptions *o) {
  return WGPUTexture::unwrap(o->texture);
}

void texture_options_get_source(const Renderer::TextureOptions *o, float *x,
                                float *y, float *width, float *height) {
  *x = o->source.x;
  *y = o->source.y;
  *width = o->source.width;
  *height = o->source.height;
}

void texture_options_get_dest(const Renderer::TextureOptions *o, float *x,
                              float *y, float *width, float *height) {
  *x = o->dest.x;
  *y = o->dest.y;
  *width = o->dest.width;
  *height = o->dest.height;
}

void texture_options_get_tint(const Renderer::TextureOptions *o, float *r,
                              float *g, float *b, float *a) {
  *r = o->tint.r;
  *g = o->tint.g;
  *b = o->tint.b;
  *a = o->tint.a;
}

void texture_options_get_flip(const Renderer::TextureOptions *o, bool *x,
                              bool *y) {
  *x = o->flippedX;
  *y = o->flippedY;
}

void texture_options_get_origin(const Renderer::TextureOptions *o, float *x,
                                float *y) {
  *x = o->origin.x;
  *y = o->origin.y;
}

double texture_options_get_rotation(const Renderer::TextureOptions *o) {
  return o->rotation;
}

size_t texture_options_get_vec_count(const Renderer::TextureOptions *o) {
  return o->vecs.size();
}

bool texture_options_get_vec(const Renderer::TextureOptions *o, size_t index,
                             float *x, float *y, float *r, float *g, float *b,
                             float *a) {
  if (index >= o->vecs.size())
    return false;
  const auto &p = o->vecs[index];
  *x = p.vec.x;
  *y = p.vec.y;
  *r = p.color.r;
  *g = p.color.g;
  *b = p.color.b;
  *a = p.color.a;
  return true;
}

const uint16_t *texture_options_get_indices(const Renderer::TextureOptions *o,
                                            size_t *len) {
  *len = o->indices.size();
  return o->indices.data();
}

} // extern "C"

static std::vector<uint32_t> glsl_to_spirv_wgpu(glslang_stage_t stage,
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
    /* println doesn't work through emscripten */
    printf("GLSL preprocessing failed\n%s\n%s\n",
           glslang_shader_get_info_log(shader),
           glslang_shader_get_info_debug_log(shader));
    glslang_shader_delete(shader);
    panic("");
  }

  if (!glslang_shader_parse(shader, &input)) {
    /* println doesn't work through emscripten */
    printf("GLSL parsing failed\n%s\n%s\n%s\n",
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
    /* println doesn't work through emscripten */
    printf("GLSL linking failed\n%s\n%s\n",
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

Shader *WGPURenderer::shader_from_builder(ShaderBuilder *builder) {
  auto vert =
      glsl_to_spirv_wgpu(GLSLANG_STAGE_VERTEX, builder->mVertShader.c_str());
  auto frag =
      glsl_to_spirv_wgpu(GLSLANG_STAGE_FRAGMENT, builder->mFragShader.c_str());

  std::vector<il_wgpu_variable> variables;
  for (auto var : builder->mVariables) {
    if (var.type() == Variable::Type::Texture) {
      printf("WARNING: texture shader variables are not supported by wgpu\n");
      continue;
    }
    variables.push_back({var.value().u8, var.size()});
  }

  il_wgpu_shader *shader =
      il_wgpu_new_shader(mHandle, vert.data(), vert.size(), frag.data(),
                         frag.size(), variables.data(), variables.size());

  return new WGPUShader(shader);
};
#endif