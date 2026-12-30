#include "ioilib/window.hpp"
#include "../../shared/window.hpp"
#if !defined(IOILIB_NO_DRM)
#include "drm/window.hpp"
#endif
#include "wayland/window.hpp"
#include "xkb.h"

#include <ioilib/utils/panic.hpp>

#ifdef IOILIB_DEBUG
#include "x11/window.hpp"
#endif

Window *WindowBuilder::build(std::string title) {
  xkb_library_setup();

  std::string env = std::string(getenv("XDG_SESSION_TYPE"));
  if ((getenv("WAYLAND_DISPLAY") || env == "wayland") && !getenv("FORCE_X11")) {
  setup_wayland:
    setup_wayland_func_table();
    auto win = new WaylandWindow(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
  } else if (getenv("DISPLAY") || env == "x11") {
    /*
     Valve's Gamescope doesn't support Wayland by default, but we can force it
    to launch our program without having to publish X11 support if we redirect
    this environment variable, and the game works just fine.
    If I understand correctly, this is taking advantage of an unfinished feature
    that will be avaliable later. But since we don't rely too much on interfaces
    that Gamescope doesn't have, it's fine.
     */
    if (getenv("GAMESCOPE_WAYLAND_DISPLAY") != NULL) {
      setenv("WAYLAND_DISPLAY", getenv("GAMESCOPE_WAYLAND_DISPLAY"), 1);
      goto setup_wayland;
    }
    /* We support X11 by necessity because RenderDoc doesn't support Wayland.
     * However, uh...I don't wanna provide forward facing support for a backend
     * I don't wanna finish. So we only do this for debug builds.
     */
#if defined(IOILIB_DEBUG) and !defined(IOILIB_USE_WGPU) and defined(HAS_XCB)
    auto win = new X11Window(title, mFlags, mWidth, mHeight);
    win->internal_gamepad_setup();
    return win;
#else
    panic("{} does not support X11/XLibre. "
#if defined(IOILIB_DEBUG) and !defined(HAS_XCB)
          "(and this debug build doesn't support it because the machine "
          "compiling it doesn't have the xcb devel libraries) "
#endif
#if defined(IOILIB_DEBUG) and !defined(IOILIB_USE_WGPU)
          "(and x11 is disabled when using wgpu) "
#endif
          "Please, either\n"
          "* Switch to a Wayland compositor\n"
          "* Launch a Wayland compositor in another window and play the game "
          "from there.\n"
          "* Play the game under Wine/Proton.\n"
          // "* Launch the game in a new TTY session (it supports KMSDRM)\n"
          ,
          (title.empty()) ? "This application" : title.c_str());
#endif
#ifndef IOILIB_NO_DRM
  } else if (env == "tty" || env.empty()) {
    auto win = DRMWindow::init(title, mFlags, mWidth, mHeight);
    if (win.has_value()) {
      win.value()->internal_gamepad_setup();
      return win.value();
    } else {
      panic("Failed to be able to create a DRM session (something we tried to "
            "do because {})",
            (env == "tty") ? "XDG_SESSION_TYPE was set to tty"
                           : "XDG_SESSION_TYPE was blank (and "
                             "WAYLAND_DISPLAY/DISPLAY is unset)");
    }
#endif
  } else {
    panic("Unknown XDG_SESSION_TYPE value '{}'. Are you running a "
          "Wayland session or under a TTY?",
          env.c_str());
  }
}
