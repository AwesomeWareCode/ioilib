#include "ioilib/window.hpp"
#include "../../shared/window.hpp"
#include "drm/window.hpp"
#include "wayland/window.hpp"
#include "xkb.h"

#ifdef IOILIB_DEBUG
#include "x11/window.hpp"
#endif

Window *WindowBuilder::build(std::string title) {
  xkb_library_setup();

  std::string env = std::string(getenv("XDG_SESSION_TYPE"));
  if (env == "x11") {
    /*
     Valve's Gamescope doesn't support Wayland by default, but we can force it
    to launch our program without having to publish X11 support if we redirect
    this environment variable (and amazingly, the game works just fine).

    I think a Valve employee somewhere is going to want to have my head for
    this.
     */
    if (getenv("GAMESCOPE_WAYLAND_DISPLAY") != NULL) {
      setenv("WAYLAND_DISPLAY", getenv("GAMESCOPE_WAYLAND_DISPLAY"), 1);
      WINDOW_BACKEND = WIN_BACKEND_WAYLAND;
      setup_wayland_func_table();
      auto win = new WaylandWindow(title, mFlags, mWidth, mHeight);
      win->internal_gamepad_setup();
      return win;
    }
#ifdef IOILIB_DEBUG
    WINDOW_BACKEND = WIN_BACKEND_X11;
    auto win = new X11Window(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
#else
    panic("{} does not support X11/XLibre. Please either switch to a Wayland "
          "compositor, launch a Wayland compositor in a window by executing it "
          "from the terminal, or play the game under Wine/Proton.",
          title.c_str());
#endif
  } else if (env == "wayland") {
    WINDOW_BACKEND = WIN_BACKEND_WAYLAND;
    setup_wayland_func_table();
    auto win = new WaylandWindow(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
  } else if (env == "tty") {
    WINDOW_BACKEND = WIN_BACKEND_KMSDRM;
    auto win = DRMWindow::init(title, mFlags, mWidth, mHeight);
    if (win.has_value()) {
      win.value()->internal_gamepad_setup();
      return win.value();
    } else {
      panic("Failed to be able to create a DRM session");
    }
  } else {
    if (env.empty()) {
      WINDOW_BACKEND = WIN_BACKEND_KMSDRM;
      auto win = DRMWindow::init(title, mFlags, mWidth, mHeight);
      if (win.has_value()) {
        win.value()->internal_gamepad_setup();
        return win.value();
      } else {
        panic("Not only is XDG_SESSION_TYPE not set but we failed to be able "
              "to create a DRM session");
      }
    }
    panic("Unknown XDG_SESSION_TYPE value '{}'. Are you running a "
          "Wayland session or under a TTY?",
          env.c_str());
  }
}
