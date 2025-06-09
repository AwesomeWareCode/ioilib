/**

Definitions for virtual classes that are only needed internally.

*/

#pragma once

#include "../utils/VkBootstrap/VkBootstrap.h"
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
