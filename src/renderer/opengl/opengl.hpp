#pragma once

#include "../../utils/vma/vk_mem_alloc.hpp"

#include "../../platform/shared/window.hpp"
#include "../common/vertex.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

class GLShader : public Shader {
  unsigned int mVert = NULL;
  unsigned int mFrag = NULL;
  unsigned int mProgram = NULL;

  friend class GLRenderer;

public:
};

class GLRenderer : public Renderer,
                   public std::enable_shared_from_this<GLRenderer> {
  WindowWithVulkanAndGL *mWindow;
  GLShader *mShader;

public:
  GLRenderer(WindowWithVulkanAndGL *win, bool *avail);
  ~GLRenderer();

  void begin_rendering() override;
  void end_rendering() override;

  void begin_texture_render(Texture *target) override;
  void end_texture_render() override;

  void set_shader(Shader *shader) override;
  void reset_shader() override;

  void clear_background(Color color) override;
  int64_t fps() override;
  void set_target_fps(int64_t fps) override;
  Texture *load_texture_from_image(Image image) override;
  Texture *load_texture_blank(uint32_t width, uint32_t height) override;
  Texture *load_texture_blank_ex(uint32_t width, uint32_t height,
                                 uint32_t length,
                                 TextureFormat format) override;
  void update_texture(Texture *texture, std::vector<uint8_t>) override;
  void draw_texture_opt(TextureOptions options) override;
  Shader *shader_from_builder(class ShaderBuilder &builder) override;

  size_t gpu_num() override;

  void screenshot(void (*)(Image *)) override;
};

class GLTexture : public Texture {
  int mID;
  int mWidth;
  int mHeight;
  unsigned char *mData;
  size_t mLength;

  VertexBase mVerts[4] = {
      VertexBase(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      VertexBase(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      VertexBase(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      VertexBase(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
  };
  Vec3 mPos[4] = {
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
  };

  unsigned int mVAO;
  union {
    struct {
      unsigned int pos;
      unsigned int color;
      unsigned int texCoord;
      unsigned int verts;
      unsigned int indices;
    };
    unsigned int buffers[6];
  } mBuffers;

public:
  GLTexture(int id, int width, int height, unsigned char *data, size_t length)
      : mID(id), mWidth(width), mHeight(height), mData(data),
        mLength(length) {};
  ~GLTexture() { free(mData); }

  int width() override;
  int height() override;
  void set_filter(TextureFilter filter) override;
  void set_wrap(TextureWrap wrap) override;
  void set_shader(class Shader *shader) override;
  void copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) override;
  Image to_image() override;

  friend class GLRenderer;
};
