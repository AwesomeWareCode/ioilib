#ifdef __linux__
#include "window.hpp"

void WaylandWindow::pointer_button(void *data, struct wl_pointer *pointer,
                                   uint32_t serial, uint32_t time,
                                   uint32_t button, uint32_t state) {
  WaylandWindow *self = (WaylandWindow *)data;

  // If the user presses the left pointer button, start an interactive move
  // of the toplevel
  if (button == BTN_LEFT && state == WL_POINTER_BUTTON_STATE_PRESSED) {
    // xdg_toplevel_move(self->mXDGTopLevel, self->mSeat, serial);
  }
}

void WaylandWindow::pointer_enter(void *, struct wl_pointer *, uint32_t,
                                  struct wl_surface *, wl_fixed_t, wl_fixed_t) {
}

void WaylandWindow::pointer_leave(void *, struct wl_pointer *, uint32_t,
                                  struct wl_surface *) {}

void WaylandWindow::pointer_motion(void *, struct wl_pointer *, uint32_t,
                                   wl_fixed_t, wl_fixed_t) {}

void WaylandWindow::pointer_axis(void *, struct wl_pointer *, uint32_t,
                                 uint32_t, wl_fixed_t) {}
#endif