#ifdef __linux__
#include "ioilib/utils/print.hpp"
#include "window.hpp"
#include <wayland-client-protocol.h>

void WaylandWindow::xdg_toplevel_configure(void *data,
                                           struct xdg_toplevel *xdg_toplevel,
                                           int32_t width, int32_t height,
                                           struct wl_array *states) {
  WaylandWindow *self = (WaylandWindow *)data;

  if (self->mFlags.windowResizable) {
    if (width != 0 && height != 0) {
      self->mWidth = width;
      self->mHeight = height;
    }

    wl_surface_commit(self->mSurface);
  }

  return;
};

void WaylandWindow::decoration_configure(
    void *data, struct zxdg_toplevel_decoration_v1 *zxdg_toplevel_decoration_v1,
    uint32_t mode) {
  println("decoration configure");
}

void WaylandWindow::xdg_toplevel_handle_close(
    void *data, struct xdg_toplevel *xdg_toplevel) {
  WaylandWindow *self = (WaylandWindow *)data;
  // Stop running if the user requests to close the toplevel
  self->running = false;
};

void WaylandWindow::xdg_wm_base_handle_ping(void *data,
                                            struct xdg_wm_base *xdg_wm_base,
                                            uint32_t serial) {
  // The compositor will send us a ping event to check that we're responsive.
  // We need to send back a pong request immediately.
  xdg_wm_base_pong(xdg_wm_base, serial);
}

void WaylandWindow::xdg_surface_handle_configure(
    void *data, struct xdg_surface *xdg_surface, uint32_t serial) {
  WaylandWindow *self = (WaylandWindow *)data;

  // The compositor configures our surface, acknowledge the configure event
  xdg_surface_ack_configure(xdg_surface, serial);

  if (self->configured) {
    // If this isn't the first configure event we've received, we already
    // have a buffer attached, so no need to do anything. Commit the
    // surface to apply the configure acknowledgement.
    wl_surface_commit(self->mSurface);
  }

  self->configured = true;
}

void WaylandWindow::shell_surface_ping(void *data,
                                       struct wl_shell_surface *shell_surface,
                                       uint32_t serial) {};
void WaylandWindow::shell_surface_configure(
    void *data, struct wl_shell_surface *shell_surface, uint32_t edges,
    int32_t width, int32_t height) {};

void WaylandWindow::shell_surface_popup_done(
    void *data, struct wl_shell_surface *shell_surface) {};
#endif