/**

Definitions for virtual classes that are only needed internally.

*/

#pragma once

#include "../../renderer/vulkan/instance_holder.h"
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
};

class WindowWithVulkanAndGL : public WindowWithGL {
protected:
  bool mHasVulkan = true;

public:
  std::vector<GPUInfo> get_gpus() override;
  Renderer *get_renderer(size_t idx) override;

  virtual vkInstanceHolder vk_instance_holder() = 0;
  virtual VkInstance vk_instance() = 0;
  virtual VkSurfaceKHR vk_surface() = 0;

  const bool has_vulkan() { return mHasVulkan; }

  const bool validation_layers() {
#ifdef IOILIB_DEBUG
    return true;
#else
    return false;
#endif
  }
};

class DesktopPlatform : public WindowWithVulkanAndGL {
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

typedef enum WINDOW_BACKEND_ENUM {
  WIN_BACKEND_UNKNOWN,
  WIN_BACKEND_X11,
  WIN_BACKEND_WAYLAND,
  WIN_BACKEND_WIN32,
  WIN_BACKEND_KMSDRM,
  WIN_BACKEND_COCOA,
} WINDOW_BACKEND_ENUM;
extern WINDOW_BACKEND_ENUM WINDOW_BACKEND;

int key_to_native_key(KeyboardKey key);
KeyboardKey native_key_to_key(int key);

// Common enum for setting/testing the state of keyboard/mouse
enum {
  BITWISE_BUTTON_DOWN = 0b0001,
  BITWISE_BUTTON_PRESSED = 0b0010,
  BITWISE_BUTTON_RELEASED = 0b0100,
  BITWISE_BUTTON_READY_REMOVE = 0b1000,
};
