#include "ioilib/window.hpp"
#include "window.hpp"
#include <cstdlib>
#include <memory>
#include <vector>

#ifdef __linux__
#endif
#ifdef __WIN32__
#include "win32/window.hpp"
#endif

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

WindowBuilder &WindowBuilder::width(int width) {
  this->mWidth = width;
  return *this;
};

WindowBuilder &WindowBuilder::height(int height) {
  this->mHeight = height;
  return *this;
};

#ifdef __linux__

#endif

#ifdef __WIN32__
Window *WindowBuilder::build(std::string title) {
  return new Win32Window(title, mFlags, mWidth, mHeight);
}
#endif
