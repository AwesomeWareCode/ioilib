#include "../window.hpp"
#include <ioilib/utils/print.hpp>

void WaylandWindow::handle_global(void *data, struct wl_registry *registry,
                                  uint32_t name, const char *interface,
                                  uint32_t version) {
  WaylandWindow *self = (WaylandWindow *)data;

  std::string inter = std::string(interface);

  if (inter == wl_seat_interface.name) {
    self->mSeat = (struct wl_seat *)wl_registry_bind(registry, name,
                                                     &wl_seat_interface, 1);
    wl_seat_add_listener(self->mSeat, &self->mSeatListener, self);
  } else if (inter == wl_compositor_interface.name) {
    self->mCompositor = (struct wl_compositor *)wl_registry_bind(
        registry, name, &wl_compositor_interface, 1);
  } else if (inter == wl_shm_interface.name) {
    self->mShm =
        (struct wl_shm *)wl_registry_bind(registry, name, &wl_shm_interface, 1);
    ;
  } else if (inter == xdg_wm_base_interface.name) {
    self->mXDGWMBase = (struct xdg_wm_base *)wl_registry_bind(
        registry, name, &xdg_wm_base_interface, 1);
    xdg_wm_base_add_listener(self->mXDGWMBase, &self->mXDGWMBaseListener, self);
  } else if (inter == zxdg_decoration_manager_v1_interface.name) {
    self->mDecorationManager =
        (struct zxdg_decoration_manager_v1 *)wl_registry_bind(
            registry, name, &zxdg_decoration_manager_v1_interface, 1);
  } else if (inter == wp_cursor_shape_manager_v1_interface.name) {
    self->mCursorShape = (struct wp_cursor_shape_manager_v1 *)wl_registry_bind(
        registry, name, &wp_cursor_shape_manager_v1_interface, 1);
  } else if (inter == wl_output_interface.name) {
    struct wl_output *output_raw = (struct wl_output *)wl_registry_bind(
        registry, name, &wl_output_interface, 1);
    WaylandOutput *output = new WaylandOutput(output_raw);
    wl_output_add_listener(output_raw, &self->mOutputListener, output);
    self->mOutputs.push_back(output);
  } else if (inter == xdg_toplevel_icon_manager_v1_interface.name) {
    self->mIconManager =
        (struct xdg_toplevel_icon_manager_v1 *)wl_registry_bind(
            registry, name, &xdg_toplevel_icon_manager_v1_interface, 1);
  } else if (inter == wp_drm_lease_device_v1_interface.name) {
    self->mDRMLeaseDevice = (struct wp_drm_lease_device_v1 *)wl_registry_bind(
        registry, name, &wp_drm_lease_device_v1_interface, 1);
    wp_drm_lease_device_v1_add_listener(self->mDRMLeaseDevice,
                                        &self->mDRMLeaseListener, self);
  } else if (inter == xx_zone_manager_v1_interface.name) {
    self->mZoneManager = (struct xx_zone_manager_v1 *)wl_registry_bind(
        registry, name, &xx_zone_manager_v1_interface, 1);
  } else {
#ifdef IOILIB_DEBUG
    println("unhandled interface: {}\n", inter.c_str());
#endif
  }
}

void WaylandWindow::handle_global_remove(void *data,
                                         struct wl_registry *registry,
                                         uint32_t name) {
  // Who cares
}
