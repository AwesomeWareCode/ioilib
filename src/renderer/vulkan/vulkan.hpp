#pragma once

#include "../../platform/shared/window.hpp"
#include "../../utils/vma/vk_mem_alloc.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "vkcmd.hpp"
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <functional>
#include <list>
#include <memory>
#include <string>
#include <vector>
#include <vulkan/vulkan_core.h>

#define MAX_FRAMES_IN_FLIGHT 4

// MinGW's copy of vk_enum_string_helper.h is busted.
#ifndef __MINGW32__
#include <vulkan/vk_enum_string_helper.h>
#endif

// forward declarations of the vulkan renderer's subclasses.
class VSetup;
class Swapchain;
class CommandPool;
class Buffer;
typedef struct SwapchainImage SwapchainImage;

class VulkanRenderer : public Renderer,
                       public std::enable_shared_from_this<VulkanRenderer> {
  WindowWithVulkan *mWindow;

  VSetup *mSetup = nullptr;
  Swapchain *mSwapchain = nullptr;
  Shader *mShader = nullptr;
  std::array<CommandPool *, MAX_FRAMES_IN_FLIGHT> mCommandPools = {
      nullptr, nullptr, nullptr, nullptr};

  bool mFullySetup = false;

  SwapchainImage *mCurrentSwapchainImage;
  std::vector<VkSemaphore> mImageAvaliableSemaphores;
  std::vector<VkSemaphore> mRenderFinishedSemaphores;

  std::vector<VkFence> mInFlightFences;

  std::list<class VertexBuffer *> mBuffersForDestroying;

  std::chrono::time_point<std::chrono::high_resolution_clock> mFrameTimer;
  uint32_t mFPS;
  double mMaxTime = 0;

  uint32_t mFrameNumber = 0;
  uint32_t mImageIndex = 0;

  bool mInRenderPass = false;

  // texture to be drawn back to the swap chain
  Texture *mSelTex;
  // it's actually a reference to a stack of textures, and the latest is used.
  std::vector<Texture *> mSelTextureStack;

  bool mInCommandBuffer = false;

  VmaAllocator mAllocator;

  void resize();
  void start_tex_render_pass(Texture *tex, Texture *destTex);
  void end_tex_render_pass();
  void execute_commands();
  void image_copy_command_execute();
  static void draw_framebuffer_as_quad(VulkanRenderer *self);
  static void draw_framebuffer_as_blit(VulkanRenderer *self);
  std::function<void(VulkanRenderer *self)> mDrawFunc =
      draw_framebuffer_as_blit;

  struct TextureCopyCommand {
  public:
    Texture *srcTexture;
    Texture *destTexture;
    Vec2 source;
    Vec2 dest;
  };

  std::vector<VRC> mCommands;
  std::vector<TextureCopyCommand> mTextureCopyCommands;
  std::vector<Texture *> mLoadedTextures;

  Texture *internal_load_texture_blank(uint32_t width, uint32_t height,
                                       uint32_t length, VkFormat format);
  std::vector<VkFramebuffer> mFramebuffers;
  std::vector<Texture *> mFrametextures;

  VkClearValue mClearColor = {.color = {
                                  0.0f,
                                  0.0f,
                                  0.0f,
                                  0.0f,
                              }};

  int mKnownWidth = 0;
  int mKnownHeight = 0;

  friend class VulkanTexture;
  friend class VulkanShader;

public:
  VulkanRenderer(WindowWithVulkan *win);
  ~VulkanRenderer();
  void init(size_t idx);
  uint32_t find_mem_type(uint32_t typeFilter, VkMemoryPropertyFlags properties);

  Buffer *create_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                        VkMemoryPropertyFlags properties);

  inline WindowWithVulkan *window() {
#ifdef IOILIB_DEBUG
    assert(mWindow != nullptr);
#endif
    return mWindow;
  }
  inline VSetup *setup() {
#ifdef IOILIB_DEBUG
    assert(mSetup != nullptr);
#endif
    return mSetup;
  }
  inline Swapchain *swapchain() {
#ifdef IOILIB_DEBUG
    assert(mSwapchain != nullptr);
#endif
    return mSwapchain;
  }
  inline CommandPool *command_pool() {
#ifdef IOILIB_DEBUG
    assert(mCommandPools[mFrameNumber] != nullptr);
#endif
    return mCommandPools[mFrameNumber];
  }
  inline VmaAllocator allocator() {
#ifdef IOILIB_DEBUG
    assert(mAllocator != nullptr);
#endif
    return mAllocator;
  }
  inline int image_index() { return mImageIndex; }

  inline Texture *selected_texture() {
#ifdef IOILIB_DEBUG
    assert(mSelTex != nullptr);
#endif
    return mSelTex;
  }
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
  Shader *load_shader(std::string fragShader, std::string vertShader) override;

  size_t gpu_num() override;
};

class HasVulkanRenderer {
  VulkanRenderer *mRenderer;

public:
  VulkanRenderer *renderer() {
    assert(mRenderer != nullptr);
    return mRenderer;
  }
  void set_renderer(VulkanRenderer *ptr) { mRenderer = ptr; };
};

extern VkCommandBufferBeginInfo COMMON_COMMAND_BUFFER_BEGIN_INFO;

// #define MAX_FRAMES_IN_FLIGHT 2

// Since MinGW's copy of vk_enum_string_helper.h is busted, we can't use
// string_VkResult
#ifndef __MINGW32__
#define VK_CMD(cmd)                                                            \
  do {                                                                         \
    VkResult res = cmd;                                                        \
    if (res != VK_SUCCESS) {                                                   \
      panic("Error at {}:{}\n{}\n{}", __FILE__, __LINE__, #cmd,                \
            string_VkResult(res));                                             \
    }                                                                          \
  } while (0);
#else
#define VK_CMD(cmd)                                                            \
  do {                                                                         \
    VkResult res = cmd;                                                        \
    if (res != VK_SUCCESS) {                                                   \
      panic("Error at {}:{}\n{}\n{}", __FILE__, __LINE__, res);                \
    }                                                                          \
  } while (0);
#endif
