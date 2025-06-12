#pragma once

#include "../../utils/vma/vk_mem_alloc.hpp"
#include "../../window/internal.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "vkcmd.hpp"
#include <cassert>
#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

// forward declarations of the vulkan renderer's subclasses.
class VSetup;
class Swapchain;
class CommandPool;
class Buffer;

class VulkanRenderer : public Renderer,
                       public std::enable_shared_from_this<VulkanRenderer> {
  WindowWithVulkan *mWindow;

  VSetup *mSetup = nullptr;
  Swapchain *mSwapchain = nullptr;
  Shader *mShader = nullptr;
  CommandPool *mCommandPool = nullptr;

  std::vector<VkSemaphore> mImageAvaliableSemaphores;
  std::vector<VkSemaphore> mRenderFinishedSemaphores;
  std::vector<VkFence> mInFlightFences;

  std::chrono::time_point<std::chrono::high_resolution_clock> mFrameTimer;
  uint32_t mFPS;
  uint32_t mFrameNumber = 0;
  uint32_t mImageIndex = 0;

  // textures to be drawn back to the swap chain
  Texture *mSelTex;

  VmaAllocator mAllocator;

  struct SwapchainCapabilitiesDetails {};

  int mKnownWidth;
  int mKnownHeight;
  void resize();

  void start_tex_render_pass(Texture *tex);
  void end_tex_render_pass();

  void execute_commands();

  static void draw_framebuffer_as_quad(VulkanRenderer *self);
  static void draw_framebuffer_as_blit(VulkanRenderer *self);
  std::function<void(VulkanRenderer *self)> mDrawFunc =
      draw_framebuffer_as_blit;

  std::vector<VRC> mCommands;
  std::vector<Texture *> mLoadedTextures;

  VkClearValue mClearColor = {
      1.0f,
      0.0f,
      0.0f,
      0.0f,
  };

public:
  std::vector<VkFramebuffer> mFramebuffers;

  std::vector<Texture *> mFrametextures;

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
    assert(mCommandPool != nullptr);
#endif
    return mCommandPool;
  }
  inline bool command_pool_ready() { return mCommandPool != nullptr; }
  inline VmaAllocator allocator() {
#ifdef IOILIB_DEBUG
    assert(mAllocator != nullptr);
#endif
    return mAllocator;
  }
  inline int image_index() { return mImageIndex; }

  void begin_rendering() override;
  void end_rendering() override;

  void begin_texture_render(Texture &target) override;
  void end_texture_render() override;

  void set_shader(Shader *shader) override;
  void reset_shader() override;

  void clear_background(Color color) override;
  int64_t fps() override;
  void set_target_fps(int64_t fps) override;
  Texture *load_texture(std::string fileName) override;
  Texture *load_texture_from_image(Image image) override;
  Texture *load_texture_blank(uint32_t width, uint32_t height) override;
  void update_texture(Texture *texture, std::vector<uint8_t>) override;
  void draw_texture(Texture *texture, Rectangle source, Rectangle dest,
                    Vec2 origin, float rotation, Color tint) override;
  void draw_text(std::string text, int posX, int posY, int fontSize,
                 Color color) override;
  int measure_text(std::string text, int fontSize) override;
  Shader *load_shader(std::string fragShader, std::string vertShader) override;

  size_t gpu_num() override;

  // semi-constant info for load_texture_blank.
  VkImageCreateInfo mLoadTextureBlank_ImgInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = VK_FORMAT_B8G8R8A8_SRGB,
      .extent =
          (VkExtent3D){
              .width = 0,  // These are set when the load_texture_blank function
                           // actually activates.
              .height = 0, // These are set when the load_texture_blank function
                           // actually activates.
              .depth = 1,
          },
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .tiling = VK_IMAGE_TILING_OPTIMAL,
      .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
               VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
               VK_IMAGE_USAGE_TRANSFER_DST_BIT,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,

      // ignored because sharing mode isn't set to concurrent.
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = nullptr,

      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  };

  VmaAllocationCreateInfo gLoadTextureBlank_AllocInfo{
      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
      .usage = VMA_MEMORY_USAGE_AUTO,
  };
};

class HasVulkanRenderer {
  std::shared_ptr<VulkanRenderer> mRenderer;

public:
  std::shared_ptr<VulkanRenderer> renderer() {
    assert(mRenderer != nullptr);
    return mRenderer;
  }
  void set_renderer(std::shared_ptr<VulkanRenderer> ptr) { mRenderer = ptr; };
};

extern VkCommandBufferBeginInfo COMMON_COMMAND_BUFFER_BEGIN_INFO;

// #define MAX_FRAMES_IN_FLIGHT 2
#define MAX_FRAMES_IN_FLIGHT 4

#define VK_CMD(cmd)                                                            \
  do {                                                                         \
    VkResult res = cmd;                                                        \
    if (res != VK_SUCCESS) {                                                   \
      panic("Error at {}:{}\n{}\n{}", __FILE__, __LINE__, #cmd,                \
            string_VkResult(res));                                             \
    }                                                                          \
  } while (0);