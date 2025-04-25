
#include "../../window/internal.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/window.hpp"
#include <cassert>
#include <optional>
#include <vector>
#include <vulkan/vulkan_core.h>

// forward declarations of the vulkan renderer's subclasses.
class VSetup;
class Swapchain;

#ifndef VULKAN_HPP
#define VULKAN_HPP

class VulkanRenderer : public Renderer {
  WindowWithVulkan *mWindow;

  VSetup *mSetup;
  Swapchain *mSwapchain;

  struct SwapchainCapabilitiesDetails {};

public:
  VulkanRenderer(WindowWithVulkan *win);
  ~VulkanRenderer();

  WindowWithVulkan *window() {
    assert(mWindow != nullptr);
    return mWindow;
  }
  VSetup *setup() {
    assert(mSetup != nullptr);
    return mSetup;
  }
  Swapchain *swapchain() {
    assert(mSwapchain != nullptr);
    return mSwapchain;
  }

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

#endif