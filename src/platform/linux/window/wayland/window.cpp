#include "window.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "protocol/xdg-decoration-v1.hpp"
#include "protocol/xdg-shell-client-protocol.hpp"
#include "wl_types.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <poll.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_wayland.h>

Renderer *WaylandWindow::get_renderer(size_t idx) {
  auto r = new VulkanRenderer(this);
  r->init(idx);
  return r;
};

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

  println("debug build: {}", ENABLE_VALIDATION ? "true" : "false");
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
  return !running;
}

vkb::Instance WaylandWindow::vkb() { return this->mVKBInst; }
VkInstance WaylandWindow::vk_instance() { return this->mVKBInst.instance; }
VkSurfaceKHR WaylandWindow::vk_surface() { return this->mVKSurface; }
int WaylandWindow::width() { return this->mWidth; }
int WaylandWindow::height() { return this->mHeight; }

bool WaylandWindow::flush_display() {
  while (wl_display_flush(mDisplay) == -1) {
    if (errno != EAGAIN) {
      return false;
    }

    struct pollfd fd = {wl_display_get_fd(mDisplay), POLL_OUT};

    while (poll(&fd, 1, -1) == -1) {
      if (errno != EINTR && errno != EAGAIN)
        return false;
    }
  }
  return true;
}

void WaylandWindow::prepare() {
  enum { DISPLAY_FD, KEYREPEAT_FD, CURSOR_FD, LIBDECOR_FD };
  struct pollfd fd{wl_display_get_fd(mDisplay), POLLIN};
  int timeout = 500;

  while (wl_display_prepare_read(mDisplay) != 0) {
    if (wl_display_dispatch_pending(mDisplay) > 0) {
      return;
    }
  }

  // If an error other than EAGAIN happens, we have likely been disconnected
  // from the Wayland session
  if (!flush_display()) {
    wl_display_cancel_read(mDisplay);

    running = false;
    return;
  }

  if (!poll(&fd, 1, timeout)) {
    wl_display_cancel_read(mDisplay);
    return;
  }

  if (fd.revents & POLLIN) {
    wl_display_read_events(mDisplay);
    if (wl_display_dispatch_pending(mDisplay) > 0) {
    }
  } else {
    wl_display_cancel_read(mDisplay);
  }
}

void WaylandWindow::finish() {
  int stride = mWidth * 4;
  int size = stride * mHeight;

  std::vector<unsigned int> toRemove;
  for (auto key : mKeyStateMap) {
    if (key.second == BITWISE_BUTTON_READY_REMOVE) {
      toRemove.push_back(key.first);
    } else {
      mKeyStateMap.insert_or_assign(key.first,
                                    key.second ^ !BITWISE_BUTTON_PRESSED);
    }
  }
  for (auto key : toRemove) {
    auto it = mKeyStateMap.find(key);
    mKeyStateMap.erase(it, std::next(it));
  }

  // for each button in the mouse map, reset the bitmask, but preserve
  // BITWISE_BUTTON_DOWN if it's set.
  for (auto mouse : mMouseButtonMap) {
    uint8_t bitMask = 0;
    if ((mMouseButtonMap[mouse] & BITWISE_BUTTON_DOWN) == BITWISE_BUTTON_DOWN) {
      bitMask |= BITWISE_BUTTON_DOWN;
    }
    mMouseButtonMap[mouse] = bitMask;
  }
  mMouseWheelMove = Vec2(0, 0);
}
