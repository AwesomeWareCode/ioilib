#include "../../../window/internal.hpp"
#include "../texture/texture.hpp"
#include "../utils/utils.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/window.hpp"
#include <chrono>
#include <cstdint>
#include <memory>
#include <optional>
#include <vulkan/vulkan_core.h>

#include "../utils/vk_mem_alloc.h"

#define WINDOW_WIDTH_MOD 8
#define WINDOW_HEIGHT_MOD 20

// Macro for purposes of self documenting that converts seconds to nanoseconds.
#define SECONDS_TO_NANO(x) x * 1000000000

class VulkanRenderer : public Renderer {
public:
  WindowWithVulkan *mWindow;

  class FrameData {
    VkCommandPool mCommandPool;
    VkCommandBuffer mCommandBuffer;
    VkFence mFence;
    VkSemaphore mSwapchainSemaphore;
    VkSemaphore mRenderSemaphore;

    friend class VulkanRenderer;
  };
  static constexpr unsigned int FRAME_OVERLAP = 2;

  VmaAllocator mAllocator;
  VkDevice mDevice;
  VkPhysicalDevice mChosenGPU;

  VkSwapchainKHR mSwapchain;
  VkFormat mSwapchainImageFormat;
  std::vector<VkImage> mSwapchainImages;
  std::vector<VkImageView> mSwapchainImageViews;
  VkExtent2D mSwapchainExtent;
  uint32_t mSwapchainImageIndex = 0;
  bool mResizeRequested = false;

  FrameData mFrames[FRAME_OVERLAP];
  size_t mFrameNumber;

  uint64_t mFPS;

  std::chrono::time_point<std::chrono::high_resolution_clock> mFrameTimer;

  VkQueue mGraphicsQueue;
  uint32_t mGraphicsQueueFamily;

  int mRenderWidth;
  int mRenderHeight;

  Shader *mShader;

  VulkanTexture *mFrameBuffer;
  VkExtent2D mDrawExtent;

  VulkanTexture *mWindowBorderFrameBuffer;
  VkExtent2D mWindowBorderExtent;

  // The texture that draw_texture should draw to; either the swapchain or the
  // framebuffer
  VkImage mCurrentFramebuffer;

  FrameData &cur_frame();

  void vk_init();
  void vk_init_commands();
  void vk_init_sync_structures();

  void vk_swapchain_configure(uint32_t width, uint32_t height);
  void vk_destroy_swapchain();

  void vk_init_descriptors();

  void vk_image_transition(VkCommandBuffer cmd, VkImage image,
                           VkImageLayout curLayout, VkImageLayout newLayout);

  void vk_resize();

  void vk_image_submit();
  void vk_image_present();

  void window_border_start_render();
  void window_border_render();
  void window_border_end_render();

public:
  VulkanRenderer(WindowWithVulkan *window);
  ~VulkanRenderer();

  void begin_rendering() override;
  void end_rendering() override;
  void begin_texture_render(RenderTexture &target) override;
  void end_texture_render() override;
  void begin_shader_mode(Shader *shader) override;
  void end_shader_mode() override;
  void clear_background(Color color) override;
  int64_t fps() override;
  void set_target_fps(int64_t fps) override;
  Texture &load_texture(std::string fileName) override;
  Texture &load_texture_from_image(Image image) override;
  RenderTexture &create_render_texture(int width, int height) override;
  void update_texture(Texture *texture, std::vector<uint8_t>) override;
  void draw_texture(Texture *texture, Rectangle source, Rectangle dest,
                    Vec2 origin, float rotation, Color tint) override;
  void draw_text(std::string text, int posX, int posY, int fontSize,
                 Color color) override;
  int measure_text(std::string text, int fontSize) override;
  Shader *load_shader(std::vector<uint32_t> vertBuffer,
                      std::vector<uint32_t> fragBuffer) override;
};