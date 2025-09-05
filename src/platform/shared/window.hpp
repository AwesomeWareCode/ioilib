/**

Definitions for virtual classes that are only needed internally.

*/

#pragma once

#include "../../utils/VkBootstrap/VkBootstrap.h"
#include <ioilib/window.hpp>
#include <vector>

class WindowWithVulkan : public Window {
public:
  std::vector<GPUInfo> get_gpus() override;

  virtual vkb::Instance vkb() = 0;
  virtual VkInstance vk_instance() = 0;
  virtual VkSurfaceKHR vk_surface() = 0;

  const bool validation_layers() {
#ifdef IOILIB_DEBUG
    return true;
#else
    return false;
#endif
  }
};

typedef enum WINDOW_BACKEND_ENUM {
  WIN_BACKEND_UNKNOWN,
  WIN_BACKEND_X11,
  WIN_BACKEND_WAYLAND,
  WIN_BACKEND_WIN32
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
