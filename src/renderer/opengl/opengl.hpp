#pragma once

#include "../../utils/vma/vk_mem_alloc.hpp"

#include "../../platform/shared/window.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

/*
 * Maximum number of frames to generate ahead of time.
 * Minimum seems to be 4 probably because I fucked up some check somewhere and I
 * can't check it, maximum surprisingly seems to be 8 because more then that
 * fucks with Intel's iGPU drivers? Which I mean fair enough I guess. */
#define MAX_FRAMES_IN_FLIGHT 8

// forward declarations of the vulkan renderer's subclasses.
class VSetup;
class Swapchain;
class CommandPool;
class Buffer;
typedef struct SwapchainImage SwapchainImage;

class GLRenderer : public Renderer,
                   public std::enable_shared_from_this<GLRenderer> {
  WindowWithVulkanAndGL *mWindow;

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
