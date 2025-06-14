#ifdef __linux__
#include "window.hpp"
#include "../../renderer/vulkan/vulkan.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/utils/print.hpp"
#include "protocol/xdg-decoration-v1.hpp"
#include "protocol/xdg-shell-client-protocol.hpp"
#include "wl_types.hpp"
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_wayland.h>

Renderer *WaylandWindow::get_renderer(size_t idx) {
  auto r = new VulkanRenderer(this);
  r->init(idx);
  return r;
};

void WaylandWindow::handle_global(void *data, struct wl_registry *registry,
                                  uint32_t name, const char *interface,
                                  uint32_t version) {
  WaylandWindow *self = (WaylandWindow *)data;

  std::string inter = std::string(interface);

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
  } else if (inter == zxdg_decoration_manager_v1_interface.name) {
    self->mDecorationManager =
        (struct zxdg_decoration_manager_v1 *)wl_registry_bind(
            registry, name, &zxdg_decoration_manager_v1_interface, 1);
  } else {
    // println("unhandled interface: {}\n", inter.c_str());
  }
}

void WaylandWindow::handle_global_remove(void *data,
                                         struct wl_registry *registry,
                                         uint32_t name) {
  // Who cares
}

WaylandWindow::WaylandWindow(std::string title, WindowFlags flags, int width,
                             int height) {
  mFlags = flags;
  mWidth = width;
  mHeight = height;

  // Connect to the Wayland compositor
  mDisplay = wl_display_connect(NULL);
  if (mDisplay == NULL) {
    panic("failed to create display\n");
  }

  // Obtain the wl_registry and fetch the list of globals
  mRegistry = wl_display_get_registry(mDisplay);
  wl_registry_add_listener(mRegistry, &mRegistryListener, this);
  if (wl_display_roundtrip(mDisplay) == -1) {
    panic("roundtrip failed");
  }

  // Check that all globals we require are available
  if (mShm == NULL || mCompositor == NULL || mXDGWMBase == NULL ||
      mSeat == NULL) {
    panic("no wl_shm, wl_compositor, wl_seat, or xdg_wm_base support\n");
  }

  wl_log_set_handler_client(WaylandWindow::logger);

  mXKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);

  // Create a wl_surface, a xdg_surface and a xdg_toplevel
  mSurface = wl_compositor_create_surface(mCompositor);
  mXDGSurface = xdg_wm_base_get_xdg_surface(mXDGWMBase, mSurface);
  mXDGTopLevel = xdg_surface_get_toplevel(mXDGSurface);

  xdg_surface_add_listener(mXDGSurface, &mXDGSurfaceListener, this);
  xdg_toplevel_add_listener(mXDGTopLevel, &mXDGToplevelListener, this);

  xdg_toplevel_set_title(mXDGTopLevel, title.c_str());
  xdg_toplevel_set_app_id(mXDGTopLevel, title.c_str());

  if (!mFlags.windowResizable) {
    xdg_toplevel_set_min_size(mXDGTopLevel, mWidth, mHeight);
    xdg_toplevel_set_max_size(mXDGTopLevel, mWidth, mHeight);
  }

  // Perform the initial commit and wait for the first configure event
  wl_surface_commit(mSurface);
  while (wl_display_dispatch(mDisplay) != -1 && !configured) {
  }

  // setup decorations if we can
  if (mDecorationManager != nullptr) {
    mToplevelDecoration = zxdg_decoration_manager_v1_get_toplevel_decoration(
        mDecorationManager, mXDGTopLevel);

    zxdg_toplevel_decoration_v1_add_listener(mToplevelDecoration,
                                             &mDecorationListener, this);

    zxdg_toplevel_decoration_v1_set_mode(
        mToplevelDecoration, ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE);
  }

  // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif
  // make the vulkan instance, with basic debug features
  mVKBInst = vkb::InstanceBuilder()
                 .set_app_name(title.c_str())
                 .request_validation_layers(ENABLE_VALIDATION)
#ifdef IOILIB_DEBUG
                 .use_default_debug_messenger()
#endif
                 .require_api_version(1, 0, 0)
                 .build()
                 .value();

  VkWaylandSurfaceCreateInfoKHR createInfo = (VkWaylandSurfaceCreateInfoKHR){
      .sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .display = mDisplay,
      .surface = mSurface};

  VK_CMD(vkCreateWaylandSurfaceKHR(mVKBInst.instance, &createInfo, NULL,
                                   &mVKSurface));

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

void WaylandWindow::prepare() {}

void WaylandWindow::finish() {
  int stride = mWidth * 4;
  int size = stride * mHeight;

  wl_surface_commit(mSurface);

  std::vector<unsigned int> toRemove;
  for (auto key : mKeyStateMap) {
    if (key.second == 0b100) {
      toRemove.push_back(key.first);
    } else {
      mKeyStateMap.insert_or_assign(key.first, key.second & 0b010);
    }
  }
  for (auto key : toRemove) {
    auto it = mKeyStateMap.find(key);
    mKeyStateMap.erase(it, std::next(it));
  }
}
#endif