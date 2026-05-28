#pragma once

#include "../../platform/shared/window.hpp"
#include "glad/glad.h"
#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/types.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

struct Vertex {
  Vec3 pos = Vec3(0, 0, 0);
  Color color = Color::from_rgb(1, 1, 1, 1);
  Vec2 tex_coord = Vec2(0, 0);
};

static const size_t stride = (9 * sizeof(float));

class GLShader : public Shader {
public:
  unsigned int vert = NULL;
  unsigned int frag = NULL;
  unsigned int program = NULL;
};

class GLRenderer : public Renderer,
                   public std::enable_shared_from_this<GLRenderer> {
  WindowWithGL *mWindow = NULL;
  GLShader *mShader = NULL;
  int mFPS = 0;
  int mMaxTime = 0;
  std::chrono::system_clock::time_point mFrameTimer;

  std::vector<class GLTexture *> mFramebuffers;

  unsigned int mVAO;
  union {
    struct {
      unsigned int pos;
      unsigned int color;
      unsigned int texCoord;
      unsigned int verts;
      unsigned int indices;
      unsigned int matrix;
    };
    unsigned int buffers[6];
  } mBuffers;

  Matrix mProjectionMatrix = {1.0, 0.0,  0.0, 0.0, // 1. column
                              0.0, -1.0, 0.0, 0.0, // 2. column
                              0.0, 0.0,  1.0, 0.0, // 3. column
                              0.0, 0.0,  0.0, 1.0};
  void update_shader_values();

public:
  GLRenderer(WindowWithGL *win, bool *avail);
  ~GLRenderer() override;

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
  Shader *shader_from_builder(class ShaderBuilder *builder) override;

  size_t gpu_num() override {
    /* Does OpenGL even have a concept of multiple GPUs like Vulkan does? lmao
     */
    return 1;
  };

  void screenshot(void (*)(Image *)) override {};

  void draw_polygon(std::vector<Renderer::PolygonDrawPoint> vecs,
                    std::vector<uint16_t> indices) override;
};

class GLTexture : public Texture {
  int mID;
  int mWidth;
  int mHeight;
  unsigned char *mData = NULL;
  size_t mLength;
  GLShader *mShader = nullptr;

  GLuint mFramebuffer = -1;

  Vertex mVerts[4] = {
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
  };
  Vec3 mPos[4] = {
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
  };
  Matrix mProjectionMatrix = {1.0, 0.0,  0.0, 0.0, // 1. column
                              0.0, -1.0, 0.0, 0.0, // 2. column
                              0.0, 0.0,  1.0, 0.0, // 3. column
                              0.0, 0.0,  0.0, 1.0};

#ifndef IOILIB_WEB
#define SHADER_TYPE unsigned int
#else
#define SHADER_TYPE JSObject
#endif

  SHADER_TYPE mVAO;
  union {
    struct {
      SHADER_TYPE pos;
      SHADER_TYPE color;
      SHADER_TYPE texCoord;
      SHADER_TYPE verts;
      SHADER_TYPE indices;
      SHADER_TYPE matrix;
    };
    SHADER_TYPE buffers[6];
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

  void setup_framebuffer() {
#ifdef IOILIB_WEB
    mFramebuffer = glCreateFramebuffer();
#else
    glGenFramebuffers(1, &mFramebuffer);
#endif
  };
  bool has_framebuffer() { return mFramebuffer != -1; }
  GLuint framebuffer() { return mFramebuffer; }
  void update_shader_values();

  friend class GLRenderer;
};
