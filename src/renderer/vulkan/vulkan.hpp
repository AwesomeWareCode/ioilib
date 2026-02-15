#pragma once

#include "../../platform/shared/window.hpp"
#include "../../utils/vma/vk_mem_alloc.hpp"
#include "api/vkcmd.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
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

class VulkanRenderer : public Renderer,
                       public std::enable_shared_from_this<VulkanRenderer> {
  WindowWithVulkan *mWindow;

  VSetup *mSetup = nullptr;
  Swapchain *mSwapchain = nullptr;
  Shader *mShader = nullptr;

  Texture *mFuckingFramebuffer = nullptr;

  bool mFullySetup = false;
  bool mInCommandBuffer = false;

  SwapchainImage *mCurrentSwapchainImage = NULL;

  VkSemaphore mImageAvaliableSemaphores[MAX_FRAMES_IN_FLIGHT];
  VkSemaphore mRenderFinishedSemaphores[MAX_FRAMES_IN_FLIGHT];
  VkFence mInFlightFences[MAX_FRAMES_IN_FLIGHT];
  VkFramebuffer mFramebuffers[MAX_FRAMES_IN_FLIGHT];
  CommandPool *mCommandPools[MAX_FRAMES_IN_FLIGHT];

  std::chrono::time_point<std::chrono::high_resolution_clock> mFrameTimer;
  uint32_t mFPS;
  double mMaxTime = 0;

  uint32_t mFrameNumber = 0;
  uint32_t mImageIndex = 0;

  VmaAllocator mAllocator;

  std::mutex mCommandBufferMutex;
  std::mutex mTextureLoadMutex;

  // texture to be drawn back to the swap chain
  Texture *mSelTex;
  // it's actually a reference to a stack of textures, and the latest is used.
  std::vector<Texture *> mSelTextureStack;

  std::vector<VRC> mCommands;
  std::vector<TextureCopyCommand> mTextureCopyCommands;

  PFN_vkCmdBeginRenderingKHR mPFNvkCmdBeginRenderingKHR = nullptr;
  PFN_vkCmdEndRenderingKHR mPFNvkCmdEndRenderingKHR = nullptr;

  VkClearValue mClearColor = {.color = {
                                  0.0f,
                                  0.0f,
                                  0.0f,
                                  0.0f,
                              }};

  std::vector<Texture *> mFrametextures;

  VkFramebuffer mRenderPassFramebuffer;

  int mKnownWidth = 0;
  int mKnownHeight = 0;

  void resize();
  void execute_draw_commands();
  void execute_meta_commands();
  void clear_commands() {
    mCommandBufferMutex.lock();
    mCommands.resize(0);
    mCommandBufferMutex.unlock();
  }

  void clear_command_execute(VRC cmd);
  void draw_texture_command_execute(VRC cmd, class draw_texture_state *state);
  void update_texture_command_execute(VRC cmd);
  void screenshot_command_execute(VRC cmd);
  void image_copy_command_execute();

  Texture *internal_load_texture_blank(uint32_t width, uint32_t height,
                                       uint32_t length, VkFormat format);

  // static void draw_framebuffer_as_quad(VulkanRenderer *self);
  void draw_framebuffer_as_blit();
  // std::function<void(VulkanRenderer *self)> mDrawFunc =
  // draw_framebuffer_as_blit;

  friend class VulkanTexture;
  friend class VulkanShader;

  friend void flushTexturesDynamic(VulkanRenderer *renderer,
                                   draw_texture_state *state);

public:
  VkDisplayKHR drmDisplay;

  VulkanRenderer(WindowWithVulkan *win);
  ~VulkanRenderer();
  void init(size_t idx);
  uint32_t find_mem_type(uint32_t typeFilter, VkMemoryPropertyFlags properties);

  Buffer *create_buffer(VkDeviceSize size, VkBufferUsageFlags usage,
                        VkMemoryPropertyFlags properties);

  void start_tex_render_pass(Texture *destTex);
  void end_tex_render_pass();
  void set_shader_pipeline(Shader *shader);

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
  Shader *shader_from_builder(class ShaderBuilder &builder) override;

  size_t gpu_num() override;

  void screenshot(void (*)(Image *)) override;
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

#define VK_CMD(cmd)                                                            \
  do {                                                                         \
    VkResult res = cmd;                                                        \
    if (res != VK_SUCCESS) {                                                   \
      panic("Error at {}:{}\n{}\n{}", __FILE__, __LINE__, (int)res);           \
    }                                                                          \
  } while (0);
