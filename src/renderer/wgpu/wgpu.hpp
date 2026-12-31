#ifdef IOILIB_WEB
#pragma once

#include <cassert>
#include <cstdint>
#include <ioilib/renderer.hpp>
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <ioilib/utils/panic.hpp>
#include <memory>

class WGPURenderer;
class WGPUTexture;
class WGPUShader;

struct il_wgpu_texture;
struct il_wgpu_renderer;
struct il_wgpu_shader;

class WGPUShader : public Shader {
  il_wgpu_shader *mHandle;

public:
  WGPUShader(il_wgpu_shader *handle) : mHandle(handle) {};

  static il_wgpu_shader *unwrap(Shader *shader) {
    return shader ? static_cast<WGPUShader *>(shader)->mHandle : nullptr;
  };
};

#define EARLY_EXIT_IF_NULL(pfn)                                                \
  do {                                                                         \
    if (!(pfn)) {                                                              \
      printf("WARNING: " #pfn " was null! Returning\n");                       \
      return;                                                                  \
    }                                                                          \
  } while (0)
#define EARLY_EXIT_IF_NULL_RET(pfn, ret)                                       \
  do {                                                                         \
    if (!(pfn)) {                                                              \
      printf("WARNING: " #pfn " was null! Returning " #ret "\n");              \
      return ret;                                                              \
    }                                                                          \
  } while (0)

inline struct WGPUTexturePFN {
  void (*mDestroyFunc)(il_wgpu_texture *self);
  int (*mWidthFunc)(il_wgpu_texture *self);
  int (*mHeightFunc)(il_wgpu_texture *self);
  void (*mSetFilterFunc)(il_wgpu_texture *self, TextureFilter filter);
  void (*mSetWrapFunc)(il_wgpu_texture *self, TextureWrap wrap);
  void (*mSetShaderFunc)(il_wgpu_texture *self, il_wgpu_shader *shader);
  void (*mCopyTextureFunc)(il_wgpu_texture *self, il_wgpu_texture *dst,
                           float source_x, float source_y, float dest_x,
                           float dest_y);
  struct ir_image *(*mToImageFunc)(il_wgpu_texture *self);
} texture_pfn;

extern "C" void il_wgpu_texture_populate(WGPUTexturePFN *pfn);

class WGPUTexture : public Texture {
  il_wgpu_texture *mHandle;

public:
  explicit WGPUTexture(il_wgpu_texture *handle) : mHandle(handle) {
    il_wgpu_texture_populate(&texture_pfn);
  };
  WGPUTexture(const WGPUTexture &) = delete;
  WGPUTexture &operator=(const WGPUTexture &) = delete;
  ~WGPUTexture() override { texture_pfn.mDestroyFunc(mHandle); };

  static il_wgpu_texture *unwrap(Texture *texture) {
    return texture ? static_cast<WGPUTexture *>(texture)->mHandle : nullptr;
  };

  int width() override { return texture_pfn.mWidthFunc(mHandle); };
  int height() override { return texture_pfn.mHeightFunc(mHandle); };
  void set_filter(TextureFilter filter) override {
    texture_pfn.mSetFilterFunc(mHandle, filter);
  };
  void set_wrap(TextureWrap wrap) override {
    texture_pfn.mSetWrapFunc(mHandle, wrap);
  };
  void set_shader(class Shader *shader) override {
    texture_pfn.mSetShaderFunc(mHandle, WGPUShader::unwrap(shader));
  };
  void copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) override {
    texture_pfn.mCopyTextureFunc(mHandle, unwrap(dstImage), source.x, source.y,
                                 dest.x, dest.y);
  };
  Image to_image() override {
    auto inner = texture_pfn.mToImageFunc(mHandle);
    if (!inner) {
      printf("WARNING: to_image has no pixel data for this texture\n");
      return Image::blank(1, 1);
    }
    Image image;
    image.inner = inner;
    return image;
  };
};

inline struct WGPURendererPFN {
  il_wgpu_renderer *(*mCreateFunc)(int width, int height);
  void (*mBeginRenderingFunc)(il_wgpu_renderer *self);
  void (*mEndRenderingFunc)(il_wgpu_renderer *self);
  void (*mBeginTextureRenderFunc)(il_wgpu_renderer *self,
                                  il_wgpu_texture *target);
  void (*mEndTextureRenderFunc)(il_wgpu_renderer *self);
  void (*mSetShaderFunc)(il_wgpu_renderer *self, il_wgpu_shader *shader);
  void (*mResetShaderFunc)(il_wgpu_renderer *self);
  void (*mClearBackgroundFunc)(il_wgpu_renderer *self, float r, float g,
                               float b, float a);
  int64_t (*mFPSFunc)(il_wgpu_renderer *self);
  void (*mSetTargetFPSFunc)(il_wgpu_renderer *self, int64_t fps);
  il_wgpu_texture *(*mLoadTextureFromImageFunc)(il_wgpu_renderer *self,
                                                struct ir_image *image);
  il_wgpu_texture *(*mLoadTextureBlankExFunc)(il_wgpu_renderer *self,
                                              uint32_t width, uint32_t height,
                                              uint32_t length,
                                              TextureFormat format);
  void (*mUpdateTextureFunc)(il_wgpu_renderer *self, il_wgpu_texture *texture,
                             uint8_t *data, size_t len);
  void (*mDrawTextureOptFunc)(il_wgpu_renderer *self,
                              const Renderer::TextureOptions *options);
  size_t (*mGpuNumFunc)(il_wgpu_renderer *self) = nullptr;
} pfn;

extern "C" void il_wgpu_populate(WGPURendererPFN *pfn);
/* A ShaderBuilder variable, read by the renderer on every draw */
struct il_wgpu_variable {
  const void *data;
  size_t size;
};

extern "C" void il_wgpu_set_default_shader(il_wgpu_renderer *renderer,
                                           il_wgpu_shader *shader);
extern "C" il_wgpu_shader *
il_wgpu_new_shader(il_wgpu_renderer *renderer, const uint32_t *vert_data,
                   size_t vert_size, const uint32_t *frag_data,
                   size_t frag_size, const il_wgpu_variable *variables,
                   size_t variable_count);

class WGPURenderer : public Renderer,
                     public std::enable_shared_from_this<WGPURenderer> {
  il_wgpu_renderer *mHandle;

public:
  explicit WGPURenderer(int width, int height) {
    il_wgpu_populate(&pfn);
    mHandle = pfn.mCreateFunc(width, height);
    il_wgpu_set_default_shader(mHandle, WGPUShader::unwrap(default_shader()));
  };
  WGPURenderer(const WGPURenderer &) = default;
  WGPURenderer(WGPURenderer &&) = delete;
  WGPURenderer &operator=(const WGPURenderer &) = default;
  WGPURenderer &operator=(WGPURenderer &&) = delete;
  ~WGPURenderer() {};

  void begin_rendering() override {
    EARLY_EXIT_IF_NULL(pfn.mBeginRenderingFunc);
    pfn.mBeginRenderingFunc(mHandle);
  };
  void end_rendering() override {
    EARLY_EXIT_IF_NULL(pfn.mEndRenderingFunc);
    pfn.mEndRenderingFunc(mHandle);
  };
  void begin_texture_render(Texture *target) override {
    EARLY_EXIT_IF_NULL(pfn.mBeginTextureRenderFunc);
    pfn.mBeginTextureRenderFunc(mHandle, WGPUTexture::unwrap(target));
  };
  void end_texture_render() override {
    EARLY_EXIT_IF_NULL(pfn.mEndTextureRenderFunc);
    pfn.mEndTextureRenderFunc(mHandle);
  };
  void set_shader(class Shader *shader) override {
    EARLY_EXIT_IF_NULL(pfn.mSetShaderFunc);
    pfn.mSetShaderFunc(mHandle, WGPUShader::unwrap(shader));
  };
  void reset_shader() override { pfn.mResetShaderFunc(mHandle); };
  void clear_background(Color color) override {
    EARLY_EXIT_IF_NULL(pfn.mClearBackgroundFunc);
    pfn.mClearBackgroundFunc(mHandle, color.r, color.g, color.b, color.a);
  };
  int64_t fps() override {
    EARLY_EXIT_IF_NULL_RET(pfn.mFPSFunc, 0);
    return pfn.mFPSFunc(mHandle);
  };
  void set_target_fps(int64_t fps) override {
    EARLY_EXIT_IF_NULL(pfn.mSetTargetFPSFunc);
    pfn.mSetTargetFPSFunc(mHandle, fps);
  };
  Texture *load_texture_from_image(Image image) override {
    EARLY_EXIT_IF_NULL_RET(pfn.mLoadTextureFromImageFunc, nullptr);
    auto handle = pfn.mLoadTextureFromImageFunc(mHandle, image.inner);
    return handle ? new WGPUTexture(handle) : nullptr;
  };
  Texture *load_texture_blank(uint32_t width, uint32_t height) override {
    EARLY_EXIT_IF_NULL_RET(pfn.mLoadTextureBlankExFunc, nullptr);
    return load_texture_blank_ex(width, height, width * height * 4,
                                 TextureFormat::R8G8B8A8_SRGB);
  };
  Texture *load_texture_blank_ex(uint32_t width, uint32_t height,
                                 uint32_t length,
                                 TextureFormat format) override {
    EARLY_EXIT_IF_NULL_RET(pfn.mLoadTextureBlankExFunc, nullptr);
    auto handle =
        pfn.mLoadTextureBlankExFunc(mHandle, width, height, length, format);
    return handle ? new WGPUTexture(handle) : nullptr;
  };
  void update_texture(Texture *texture, std::vector<uint8_t> arr) override {
    EARLY_EXIT_IF_NULL(pfn.mUpdateTextureFunc);
    pfn.mUpdateTextureFunc(mHandle, WGPUTexture::unwrap(texture), arr.data(),
                           arr.size());
  };
  void draw_texture_opt(TextureOptions options) override {
    EARLY_EXIT_IF_NULL(pfn.mDrawTextureOptFunc);
    pfn.mDrawTextureOptFunc(mHandle, &options);
  };
  Shader *shader_from_builder(ShaderBuilder *builder) override;
  size_t gpu_num() override { return pfn.mGpuNumFunc(mHandle); };
  void screenshot(void (*func)(Image *img)) override {
    panic("unimplemented");
  };
};
#endif