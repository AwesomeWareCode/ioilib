/**

Definitions for virtual classes that are only needed internally.

*/
#ifndef __WINDOW_INTERNAL_HPP
#define __WINDOW_INTERNAL_HPP

#include "../VkBootstrap/VkBootstrap.h"
#include <ioilib/window.hpp>

class WindowWithVulkan : public Window {
public:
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

#endif