#include "ioilib/window.hpp"
#include "internal.hpp"
#include <cstdlib>
#include <memory>
#include <vector>

#ifdef __linux__
#include "wayland/window.hpp"
#include "wayland/wl_types.hpp"
#include "x11/window.hpp"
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
Window *WindowBuilder::build(std::string title) {
  std::string env = std::string(getenv("XDG_SESSION_TYPE"));
  if (env == "x11") {
    WINDOW_BACKEND = WIN_BACKEND_X11;
    return new X11Window(title, mFlags, mWidth, mHeight);
  } else if (env == "wayland") {
    WINDOW_BACKEND = WIN_BACKEND_WAYLAND;
    setup_wayland_func_table();
    return new WaylandWindow(title, mFlags, mWidth, mHeight);
  } else {
    panic("Unknown XDG_SESSION_TYPE value '{}'. Are you running an X11 or "
          "Wayland session?",
          env.c_str());
  }
}
#endif

#ifdef __WIN32__
Window *WindowBuilder::build(std::string title) {
  return new Win32Window(title, mFlags, mWidth, mHeight);
}
#endif
