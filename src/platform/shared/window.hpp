/**

Definitions for virtual classes that are only needed internally.

*/

#pragma once

#ifndef IOILIB_WEB
#include "../../include/vulkan/vulkan_core.h"
#endif
#include <cassert>
#include <ioilib/window.hpp>
#include <vector>

class WindowWithGL : public Window {
public:
  /*
   * setup platform's opengl. Returns false if the platform doesn't do opengl.
   */
  virtual bool gl_setup() { return false; }

  virtual void gl_swap_buffers() {};
  virtual void gl_make_current() {};

  Renderer *get_renderer(size_t idx, Renderer::Type ty) override;
};

#ifndef IOILIB_WEB
class WindowWithVulkanAndGL : public WindowWithGL {
protected:
  bool mHasVulkan = true;

public:
  std::vector<GPUInfo> get_gpus() override;
  Renderer *get_renderer(size_t idx, Renderer::Type ty) override;

  virtual VkInstance vk_instance() = 0;
  virtual VkSurfaceKHR vk_surface() = 0;

  const bool has_vulkan() { return mHasVulkan; }

  /// whether Auto should pick OpenGL over Vulkan for this window, e.g.
  /// because Vulkan can't do something the window was asked for.
  virtual bool prefer_gl() { return false; }

  const bool validation_layers() {
#ifdef IOILIB_DEBUG
    return true;
#else
    return false;
#endif
  }
};
#endif

#ifndef IOILIB_WEB
class DesktopPlatform : public WindowWithVulkanAndGL {
#else
class DesktopPlatform : public WindowWithGL {
#endif
public:
  std::unordered_map<unsigned int, unsigned int> keyStateMap;
  uint8_t mouseButtonMap[7] = {0};

  bool is_key_pressed(KeyboardKey key) override;
  bool is_key_down(KeyboardKey key) override;
  bool is_key_released(KeyboardKey key) override;
  bool is_mouse_button_pressed(MouseButton button) override;
  bool is_mouse_button_down(MouseButton button) override;
  bool is_mouse_button_released(MouseButton button) override;

  void reset_state_map();
};

int key_to_native_key(KeyboardKey key);
KeyboardKey native_key_to_key(int key);

// Common enum for setting/testing the state of keyboard/mouse
enum {
  BITWISE_BUTTON_DOWN = 0b0001,
  BITWISE_BUTTON_PRESSED = 0b0010,
  BITWISE_BUTTON_RELEASED = 0b0100,
  BITWISE_BUTTON_READY_REMOVE = 0b1000,
};
