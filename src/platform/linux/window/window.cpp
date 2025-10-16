#include "ioilib/window.hpp"
#include "../../shared/window.hpp"
#include "ioilib/utils/print.hpp"
#include "wayland/window.hpp"
#include "x11/window.hpp"

Window *WindowBuilder::build(std::string title) {
  std::string env = std::string(getenv("XDG_SESSION_TYPE"));
  if (env == "x11") {
    WINDOW_BACKEND = WIN_BACKEND_X11;
    auto win = new X11Window(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
  } else if (env == "wayland") {
    WINDOW_BACKEND = WIN_BACKEND_WAYLAND;
    setup_wayland_func_table();
    auto win = new WaylandWindow(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
  } else {
    panic("Unknown XDG_SESSION_TYPE value '{}'. Are you running an X11 or "
          "Wayland session?",
          env.c_str());
  }
}
