#include "../window.hpp"

void WaylandWindow::drm_name(
    void *data, struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
    const char *name) {};
void WaylandWindow::drm_description(
    void *data, struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
    const char *description) {};
void WaylandWindow::drm_connector_id(
    void *data, struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
    uint32_t connector_id) {};
void WaylandWindow::drm_done(
    void *data, struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1) {};
void WaylandWindow::drm_withdrawn(
    void *data, struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1) {};
void WaylandWindow::drm_released(
    void *data, struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1) {};

void WaylandWindow::drm_device_drm_fd(
    void *data, struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1,
    int32_t fd) {
  ((WaylandWindow *)data)->mDRMDeviceFD = fd;
};
void WaylandWindow::drm_device_connector(
    void *data, struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1,
    struct wp_drm_lease_connector_v1 *id) {
  printf("got drm connector! %p\n", id);
  ((WaylandWindow *)data)->mDRMLeaseConnector = id;
};
void WaylandWindow::drm_device_done(
    void *data, struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1) {};
void WaylandWindow::drm_device_released(
    void *data, struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1) {};
