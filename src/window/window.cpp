#include "ioilib/window.hpp"
#include <memory>

#ifdef __linux__
#include "wayland/window.hpp"
#include "x11/window.hpp"
#endif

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
WindowBuilder &WindowBuilder::always_run() {
  this->mFlags.windowAlwaysRun = 1;
  return *this;
};
WindowBuilder &WindowBuilder::transparent() {
  this->mFlags.windowTransparent = 1;
  return *this;
};
WindowBuilder &WindowBuilder::high_dpi() {
  this->mFlags.windowHighDPI = 1;
  return *this;
};
WindowBuilder &WindowBuilder::mouse_passthrough() {
  this->mFlags.windowMousePassthrough = 1;
  return *this;
};

WindowBuilder &WindowBuilder::borderless() {
  this->mFlags.borderlessWindowedMode = 1;
  return *this;
};

WindowBuilder &WindowBuilder::msaa_4x_hint() {
  this->mFlags.MSAA4XHint = 1;
  return *this;
};
WindowBuilder &WindowBuilder::interlaced_hint() {
  this->mFlags.interlacedHint = 1;
  return *this;
};

#ifdef __linux__
Window *WindowBuilder::build(std::string title) {
  return new X11Window(title, mFlags);
  // return new WaylandWindow(title, mFlags);
}
#endif