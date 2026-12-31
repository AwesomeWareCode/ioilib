#pragma once

#include <cassert>
#include <ioilib/renderer.hpp>
#include <ioilib/shader.hpp>
#include <ioilib/types.hpp>
#include <ioilib/utils/panic.hpp>
#include <memory>

class WGPURenderer;
class WGPUTexture;

struct wgpu_texture;
struct wgpu_renderer;

static struct WGPUTexturePFN {
  void (*mDestroyFunc)(wgpu_texture *self);
  int (*mWidthFunc)(wgpu_texture *self);
  int (*mHeightFunc)(wgpu_texture *self);
  void (*mSetFilterFunc)(wgpu_texture *self, TextureFilter filter);
  void (*mSetWrapFunc)(wgpu_texture *self, TextureWrap wrap);
  void (*mSetShaderFunc)(wgpu_texture *self, Shader *shader);
  void (*mCopyTextureFunc)(wgpu_texture *self, wgpu_texture *dst,
                           float source_x, float source_y, float dest_x,
                           float dest_y);
  struct ir_image *(*mToImageFunc)(wgpu_texture *self);
} texture_pfn;

extern "C" void il_wgpu_texture_populate(WGPUTexturePFN *pfn);

class WGPUTexture : public Texture {
  wgpu_texture *mHandle;

public:
  explicit WGPUTexture(wgpu_texture *handle) : mHandle(handle) {
    il_wgpu_texture_populate(&texture_pfn);
  };
  WGPUTexture(const WGPUTexture &) = delete;
  WGPUTexture &operator=(const WGPUTexture &) = delete;
  ~WGPUTexture() override { texture_pfn.mDestroyFunc(mHandle); };

  static wgpu_texture *unwrap(Texture *texture) {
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
    texture_pfn.mSetShaderFunc(mHandle, shader);
  };
  void copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) override {
    texture_pfn.mCopyTextureFunc(mHandle, unwrap(dstImage), source.x, source.y,
                                 dest.x, dest.y);
  };
  Image to_image() override {
    Image image;
    image.inner = texture_pfn.mToImageFunc(mHandle);
    return image;
  };
};

static struct WGPURendererPFN {
  wgpu_renderer *(*mCreateFunc)(int width, int height);
  void (*mBeginRenderingFunc)(wgpu_renderer *self);
  void (*mEndRenderingFunc)(wgpu_renderer *self);
  void (*mBeginTextureRenderFunc)(wgpu_renderer *self, wgpu_texture *target);
  void (*mEndTextureRenderFunc)(wgpu_renderer *self);
  void (*mSetShaderFunc)(wgpu_renderer *self, Shader *shader);
  void (*mResetShaderFunc)(wgpu_renderer *self);
  void (*mClearBackgroundFunc)(wgpu_renderer *self, float r, float g, float b,
                               float a);
  int64_t (*mFPSFunc)(wgpu_renderer *self);
  void (*mSetTargetFPSFunc)(wgpu_renderer *self, int64_t fps);
  wgpu_texture *(*mLoadTextureFromImageFunc)(wgpu_renderer *self,
                                             struct ir_image *image);
  wgpu_texture *(*mLoadTextureBlankExFunc)(wgpu_renderer *self, uint32_t width,
                                           uint32_t height, uint32_t length,
                                           TextureFormat format);
  void (*mUpdateTextureFunc)(wgpu_renderer *self, wgpu_texture *texture,
                             uint8_t *data, size_t len);
  void (*mDrawTextureOptFunc)(wgpu_renderer *self,
                              const Renderer::TextureOptions *options);
  Shader *(*mShaderFromBuilderFunc)(wgpu_renderer *self,
                                    ShaderBuilder *builder);
  size_t (*mGpuNumFunc)(wgpu_renderer *self) = nullptr;
  void (*mScreenshotFunc)(void (*)(wgpu_renderer *self,
                                   struct ir_image *image));
} pfn;

extern "C" void il_wgpu_populate(WGPURendererPFN *pfn);

class WGPURenderer : public Renderer,
                     public std::enable_shared_from_this<WGPURenderer> {
  wgpu_renderer *mHandle;

public:
  WGPURenderer(int width, int height) {
    il_wgpu_populate(&pfn);
    mHandle = pfn.mCreateFunc(width, height);
  };
  WGPURenderer(const WGPURenderer &) = default;
  WGPURenderer(WGPURenderer &&) = delete;
  WGPURenderer &operator=(const WGPURenderer &) = default;
  WGPURenderer &operator=(WGPURenderer &&) = delete;
  ~WGPURenderer() {};

  void begin_rendering() override { pfn.mBeginRenderingFunc(mHandle); };
  void end_rendering() override { pfn.mEndRenderingFunc(mHandle); };
  void begin_texture_render(Texture *target) override {
    pfn.mBeginTextureRenderFunc(mHandle, WGPUTexture::unwrap(target));
  };
  void end_texture_render() override { pfn.mEndTextureRenderFunc(mHandle); };
  void set_shader(class Shader *shader) override {
    pfn.mSetShaderFunc(mHandle, shader);
  };
  void reset_shader() override { pfn.mResetShaderFunc(mHandle); };
  void clear_background(Color color) override {
    pfn.mClearBackgroundFunc(mHandle, color.r, color.g, color.b, color.a);
  };
  int64_t fps() override { return pfn.mFPSFunc(mHandle); };
  void set_target_fps(int64_t fps) override {
    pfn.mSetTargetFPSFunc(mHandle, fps);
  };
  Texture *load_texture_from_image(Image image) override {
    auto handle = pfn.mLoadTextureFromImageFunc(mHandle, image.inner);
    return handle ? new WGPUTexture(handle) : nullptr;
  };
  Texture *load_texture_blank(uint32_t width, uint32_t height) override {
    return load_texture_blank_ex(width, height, width * height * 4,
                                 TextureFormat::R8G8B8A8_SRGB);
  };
  Texture *load_texture_blank_ex(uint32_t width, uint32_t height,
                                 uint32_t length,
                                 TextureFormat format) override {
    auto handle =
        pfn.mLoadTextureBlankExFunc(mHandle, width, height, length, format);
    return handle ? new WGPUTexture(handle) : nullptr;
  };
  void update_texture(Texture *texture, std::vector<uint8_t> arr) override {
    pfn.mUpdateTextureFunc(mHandle, WGPUTexture::unwrap(texture), arr.data(),
                           arr.size());
  };
  void draw_texture_opt(TextureOptions options) override {
    pfn.mDrawTextureOptFunc(mHandle, &options);
  };
  Shader *shader_from_builder(ShaderBuilder *builder) override;

  size_t gpu_num() override { return pfn.mGpuNumFunc(mHandle); };
  void screenshot(void (*func)(Image *img)) override {
    panic("unimplemented");
    // return mScreenshotFunc()
  };
};
