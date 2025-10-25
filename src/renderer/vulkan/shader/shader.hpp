#pragma once

#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include "buffer/vertex.hpp"
#include "glslang_c_shader_types.h"
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <vulkan/vulkan_core.h>

struct shader_data {
  uint32_t *bytes;
  int size;
};

struct frametexture_data {
  VkImage tex;
  VkSampler sampler;
  VkImageView image_view;
};

extern "C" {
shader_data __glsl_to_spirv_vulkan(glslang_stage_t stage,
                                   const char *shader_src);

struct rs_VulkanShader *rs_VulkanShader_new(const char *vertShader,
                                            const char *fragShader,
                                            struct rs_VSetup *vsetup,
                                            VkExtent2D extent, VkFormat format,
                                            frametexture_data *data);
void rs_VulkanShader_drop(struct rs_VulkanShader *);
VkPipeline rs_VulkanShader_pipeline(struct rs_VulkanShader *);
size_t rs_VulkanShader_desc_set_size(struct rs_VulkanShader *);
VkDescriptorSet rs_VulkanShader_desc_get(struct rs_VulkanShader *, int idx);
VkPipelineLayout rs_VulkanShader_pipeline_layout(struct rs_VulkanShader *);
VkRenderPass rs_VulkanShader_render_pass(struct rs_VulkanShader *);
void rs_VulkanShader_reload(struct rs_VulkanShader *, struct rs_VSetup *vsetup,
                            VkExtent2D extent, VkFormat format,
                            frametexture_data *data);
}

class VulkanShader : public Shader, public HasVulkanRenderer {
  struct rs_VulkanShader *mRS;
  VertexBuffer *mVertexBuffer;

public:
  VkPipeline pipeline() { return rs_VulkanShader_pipeline(this->mRS); }

  size_t desc_set_size() { return rs_VulkanShader_desc_set_size(this->mRS); };
  VkDescriptorSet desc_get(int idx) {
    return rs_VulkanShader_desc_get(this->mRS, idx);
  };

  VertexBuffer *vertex_buffer() { return mVertexBuffer; }

  void reload();
  VkPipelineLayout pipeline_layout() {
    return rs_VulkanShader_pipeline_layout(this->mRS);
  }
  VkRenderPass render_pass() { return rs_VulkanShader_render_pass(this->mRS); }
  static Shader *from_builder(VulkanRenderer *r, class ShaderBuilder &builder);

  ~VulkanShader();
};
