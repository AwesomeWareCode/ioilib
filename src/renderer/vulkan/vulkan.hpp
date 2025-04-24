
#include "../../window/internal.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/window.hpp"
#include <optional>
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef VULKAN_HPP
#define VULKAN_HPP

class VulkanRenderer : public Renderer {
  WindowWithVulkan *mWindow;

  std::vector<VkPhysicalDevice>
      mPhysicalDevices; // Devices (GPUs) that are avaliable to us.
  size_t mPhysicalDeviceIndex;

  // The family indices of a device.
  struct QueueFamilies {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;
    VkBool32 presentSupport;
  };

  // The logical device that's bound to our GPU.
  VkDevice mLogicalDevice;

  struct Queues {
    VkQueue graphicsQueue;
    VkQueue presentQueue;
  } mQueues;

  // Choose a physical device (GPU) based on how good it is.
  void choose_physical_device();

  // Gives a score to a PhysicalDevice based on how suitable it is.
  // Returns -1 if it's not at all.
  size_t physical_device_suitability(VkPhysicalDevice device);
  // Get's a PhysicalDevice's name
  std::string get_physical_device_name(VkPhysicalDevice device);

  // Check whether a PhysicalDevice supports all the extensions
  bool physical_device_extension_support(VkPhysicalDevice device);

  // Return the device we currently have selected.
  VkPhysicalDevice physical_device();

  // Get the queue families for a PhysicalDevice
  VulkanRenderer::QueueFamilies get_queue_families(VkPhysicalDevice device);

  // Setup the logical device that points to our graphics card.
  void setup_logical_device();

  //
  void init_swapchain();

  struct swapchainSupportDetails {};

public:
  VulkanRenderer(WindowWithVulkan *win);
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

// The device extensions that we wanna check for support for.
const std::array<const char *, 1> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
};

#endif