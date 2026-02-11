#include "../window.hpp"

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
    uint32_t mode) {}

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

WaylandOutput::WaylandOutput(struct wl_output *output) : mOutput(output) {};

WaylandOutput::~WaylandOutput() { wl_output_release(mOutput); }

void WaylandWindow::output_geometry(void *data, struct wl_output *wl_output,
                                    int32_t x, int32_t y,
                                    int32_t physical_width,
                                    int32_t physical_height, int32_t subpixel,
                                    const char *make, const char *model,
                                    int32_t transform) {
  WaylandOutput *output = (WaylandOutput *)data;

  output->x = x;
  output->y = y;
  output->physical_width = physical_width;
  output->physical_height = physical_height;
  output->subpixel = subpixel;
  output->make = make;
  output->model = model;
  output->transform = transform;
};

void WaylandWindow::output_mode(void *data, struct wl_output *wl_output,
                                uint32_t flags, int32_t width, int32_t height,
                                int32_t refresh) {
  WaylandOutput *output = (WaylandOutput *)data;

  output->width = width;
  output->height = height;
};

void WaylandWindow::surface_enter(void *data, struct wl_surface *wl_surface,
                                  struct wl_output *output) {
  // WaylandWindow *self = (WaylandWindow *)data;
  // self->mCurrentOutput = output;
};

void WaylandWindow::surface_leave(void *data, struct wl_surface *wl_surface,
                                  struct wl_output *output) {
  // WaylandWindow *self = (WaylandWindow *)data;
  // if (self->mCurrentOutput == output) {
  //   self->mCurrentOutput = nullptr;
  // }
};
