#include "window.hpp"
#include "../../renderer/vulkan/renderer/renderer.hpp"
#include "VkBootstrap.h"
#include "ioilib/renderer.hpp"
#include "protocol/xdg-shell-client-protocol.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_wayland.h>
#include <wayland-client-protocol.h>

Renderer *WaylandWindow::get_renderer() { return new VulkanRenderer(this); };

void WaylandWindow::handle_global(void *data, struct wl_registry *registry,
                                  uint32_t name, const char *interface,
                                  uint32_t version) {
  WaylandWindow *self = (WaylandWindow *)data;

  std::string inter = std::string(interface);
  // printf("%s\n", inter.c_str());

  if (inter == wl_shm_interface.name) {
    self->mShm =
        (struct wl_shm *)wl_registry_bind(registry, name, &wl_shm_interface, 1);
  } else if (inter == wl_seat_interface.name) {
    self->mSeat = (struct wl_seat *)wl_registry_bind(registry, name,
                                                     &wl_seat_interface, 1);
    wl_seat_add_listener(self->mSeat, &self->mSeatListener, self);
  } else if (inter == wl_compositor_interface.name) {
    self->mCompositor = (struct wl_compositor *)wl_registry_bind(
        registry, name, &wl_compositor_interface, 1);
  } else if (inter == xdg_wm_base_interface.name) {
    self->mXDGWMBase = (struct xdg_wm_base *)wl_registry_bind(
        registry, name, &xdg_wm_base_interface, 1);
    xdg_wm_base_add_listener(self->mXDGWMBase, &self->mXDGWMBaseListener, self);
  } else if (inter == wl_shell_surface_interface.name) {
    self->mShellSurface = (struct wl_shell_surface *)wl_registry_bind(
        registry, name, &wl_shell_surface_interface, 1);
    wl_shell_surface_add_listener(self->mShellSurface,
                                  &self->mShellSurfaceListener, self);
  } else {
    // printf("unhandled interface: %s\n", inter.c_str());
  }
}

void WaylandWindow::handle_global_remove(void *data,
                                         struct wl_registry *registry,
                                         uint32_t name) {
  // Who cares
}

WaylandWindow::WaylandWindow(std::string title, WindowFlags flags) {
  mFlags = flags;

  // Connect to the Wayland compositor
  mDisplay = wl_display_connect(NULL);
  if (mDisplay == NULL) {
    throw std::runtime_error("failed to create display\n");
  }

  // Obtain the wl_registry and fetch the list of globals
  mRegistry = wl_display_get_registry(mDisplay);
  wl_registry_add_listener(mRegistry, &mRegistryListener, this);
  if (wl_display_roundtrip(mDisplay) == -1) {
    throw std::runtime_error("roundtrip failed");
  }

  // Check that all globals we require are available
  if (mShm == NULL || mCompositor == NULL || mXDGWMBase == NULL ||
      mSeat == NULL) {
    throw std::runtime_error(
        "no wl_shm, wl_compositor, wl_seat, or xdg_wm_base support\n");
  }

  // Create a wl_surface, a xdg_surface and a xdg_toplevel
  mSurface = wl_compositor_create_surface(mCompositor);
  mXDGSurface = xdg_wm_base_get_xdg_surface(mXDGWMBase, mSurface);
  mXDGTopLevel = xdg_surface_get_toplevel(mXDGSurface);

  xdg_surface_add_listener(mXDGSurface, &mXDGSurfaceListener, this);
  xdg_toplevel_add_listener(mXDGTopLevel, &mXDGToplevelListener, this);

  xdg_toplevel_set_title(mXDGTopLevel, title.c_str());
  xdg_toplevel_set_app_id(mXDGTopLevel, title.c_str());

  // Perform the initial commit and wait for the first configure event
  wl_surface_commit(mSurface);
  while (wl_display_dispatch(mDisplay) != -1 && !configured) {
    // This space intentionally left blank
  }

  vkb::InstanceBuilder builder;

  // make the vulkan instance, with basic debug features
  builder = builder.set_app_name("wintraced");

#ifdef IOILIB_DEBUG
#if IOILIB_DEBUG
  builder = builder.request_validation_layers(true);
#endif
#endif
  auto inst_ret = builder.use_default_debug_messenger()
                      .require_api_version(1, 3, 0)
                      .build();

  mVKBInst = inst_ret.value();

  VkWaylandSurfaceCreateInfoKHR createInfo = (VkWaylandSurfaceCreateInfoKHR){
      .sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .display = mDisplay,
      .surface = mSurface,
  };

  vkCreateWaylandSurfaceKHR(mVKBInst.instance, &createInfo, NULL, &mVKSurface);

  wl_surface_commit(mSurface);
}

WaylandWindow::~WaylandWindow() {
  xdg_toplevel_destroy(mXDGTopLevel);
  xdg_surface_destroy(mXDGSurface);
  wl_surface_destroy(mSurface);

  vkDestroySurfaceKHR(mVKBInst, mVKSurface, nullptr);

  vkDestroyInstance(mVKBInst, nullptr);

  // wl_buffer_destroy(buffer);
}

bool WaylandWindow::should_close() {
  // return running;
  return !(wl_display_dispatch(mDisplay) != -1 && running);
}

vkb::Instance WaylandWindow::vkb() { return this->mVKBInst; }
VkInstance WaylandWindow::vk_instance() { return this->mVKBInst.instance; }
VkSurfaceKHR WaylandWindow::vk_surface() { return this->mVKSurface; }
int WaylandWindow::width() { return this->mWidth; }
int WaylandWindow::height() { return this->mHeight; }

void WaylandWindow::commit() {
  int stride = mWidth * 4;
  int size = stride * mHeight;

  wl_surface_commit(mSurface);
}