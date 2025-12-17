#include "ioilib/window.hpp"
#include "../../shared/window.hpp"
#include "ioilib/utils/print.hpp"
#include "wayland/window.hpp"
#include "x11/window.hpp"

extern "C" {
void xkb_library_setup();
}

Window *WindowBuilder::build(std::string title) {
  xkb_library_setup();

  std::string env = std::string(getenv("XDG_SESSION_TYPE"));
  if (env == "x11") {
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
  } else {
    panic("Unknown XDG_SESSION_TYPE value '{}'. Are you running an X11 or "
          "Wayland session?",
          env.c_str());
  }
}
