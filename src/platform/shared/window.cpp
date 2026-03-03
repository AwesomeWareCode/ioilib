#include "ioilib/window.hpp"
#include "window.hpp"
#include "../../renderer/vulkan/vulkan.hpp"


WINDOW_BACKEND_ENUM WINDOW_BACKEND = WIN_BACKEND_UNKNOWN;

WindowBuilder WindowBuilder::init() { return WindowBuilder(); }

WindowBuilder &WindowBuilder::vsync_hint() {
  this->mFlags.vsyncHint = 1;
  return *this;
};
WindowBuilder &WindowBuilder::fullscreen_mode() {
  this->mFlags.fullscreenMode = 1;
  return *this;
};
WindowBuilder &WindowBuilder::resizable() {
  this->mFlags.windowResizable = 1;
  return *this;
};
WindowBuilder &WindowBuilder::undecorated() {
  this->mFlags.windowUndecorated = 1;
  return *this;
};

WindowBuilder &WindowBuilder::hidden() {
  this->mFlags.windowHidden = 1;
  return *this;
};
WindowBuilder &WindowBuilder::minimized() {
  this->mFlags.windowMinimized = 1;
  return *this;
};
WindowBuilder &WindowBuilder::unfocused() {
  this->mFlags.windowUnfocused = 1;
  return *this;
};
WindowBuilder &WindowBuilder::topmost() {
  this->mFlags.windowTopmost = 1;
  return *this;
};

WindowBuilder &WindowBuilder::width(int width) {
  this->mWidth = width;
  return *this;
};

WindowBuilder &WindowBuilder::height(int height) {
  this->mHeight = height;
  return *this;
};


Renderer *WindowWithVulkan::get_renderer(size_t idx)  {
  auto r = new VulkanRenderer(this);
  r->init(idx);
  r->set_shader(r->default_shader());

  return r;
};
