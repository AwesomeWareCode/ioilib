#include "window.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"
#include "../../../../renderer/vulkan/vulkan_functions.h"
#include "../xkb.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "protocol/xdg-decoration-v1.hpp"
#include "protocol/xdg-shell-client-protocol.hpp"
#include "wayland.hpp"
#include <cstddef>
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

  // if (mDRMDeviceFD != -1) {
  //   PFN_vkGetDrmDisplayEXT _vkGetDrmDisplayEXT =
  //       (PFN_vkGetDrmDisplayEXT)vkGetInstanceProcAddr(vk_instance(),
  //                                                     "vkGetDrmDisplayEXT");

  //   if (_vkGetDrmDisplayEXT) {
  //     _vkGetDrmDisplayEXT(r->setup()->physical_device(), mDRMDeviceFD,
  //                         mDRMConnectorID, &r->drmDisplay);
  //     printf("drm display %p\n", r->drmDisplay);
  //   }
  // }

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
  if (mCompositor == NULL || mXDGWMBase == NULL) {
    panic("unsupported wayland compositor; wl_compositor and xdg_wm_base must "
          "be supported at the bare "
          "minimum\n");
  }

  wl_log_set_handler_client(WaylandWindow::logger);

  if (has_xkb()) {
    mXKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
  } else {
    println("[WARNING] libxkbcommon was not found! There will be no keyboard "
            "support! ...What kind of Linux distro are you on???");
  }

  // Create a wl_surface, a xdg_surface and a xdg_toplevel
  mSurface = wl_compositor_create_surface(mCompositor);
  mXDGSurface = xdg_wm_base_get_xdg_surface(mXDGWMBase, mSurface);
  mXDGTopLevel = xdg_surface_get_toplevel(mXDGSurface);

  wl_surface_add_listener(mSurface, &mSurfaceListener, this);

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

  // setup window movement if we can
  if (mZoneManager) {
    mZoneItem = xx_zone_manager_v1_get_zone_item(mZoneManager, mXDGTopLevel);
    xx_zone_item_v1_add_listener(mZoneItem, &mZoneListener, this);

    mZone =
        xx_zone_manager_v1_get_zone(mZoneManager, this->get_current_output());
    xx_zone_v1_add_item(mZone, mZoneItem);
  }

  // setup decorations if we can
  if (mDecorationManager) {
    mToplevelDecoration = zxdg_decoration_manager_v1_get_toplevel_decoration(
        mDecorationManager, mXDGTopLevel);

    zxdg_toplevel_decoration_v1_add_listener(mToplevelDecoration,
                                             &mDecorationListener, this);

    zxdg_toplevel_decoration_v1_set_mode(
        mToplevelDecoration, ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE);
  }

  // setup drm if we can
  if (mDRMLeaseDevice && mDRMLeaseConnector) {
    println("drm device and connector found.\n");
    // mDRMLeaseRequest =
    //     wp_drm_lease_device_v1_create_lease_request(mDRMLeaseDevice);
    // wp_drm_lease_request_v1_request_connector(mDRMLeaseRequest,
    //                                           mDRMLeaseConnector);

    // mDRMLease = wp_drm_lease_request_v1_submit(mDRMLeaseRequest);

    // if (mDRMLeaseConnector) {
    //   printf("drm connector %p\n", mDRMLeaseConnector);
    //   mDRMAvaliable = true;
    // }
  }

  // Wait up to a second for the DRM connector ID, give up if nothing.
  if (mDRMAvaliable) {
    auto now = std::chrono::system_clock::now();
    println("waiting for drm fd...");
    while (mDRMDeviceFD == -1) {
      if ((std::chrono::system_clock::now() - now).count() >= 1000000000) {
        println("gave up.");
        break;
      }
    }
    if (mDRMDeviceFD != -1) {
      println("drm fd {}", mDRMDeviceFD);
    }
  }

  // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif

  println("debug build: {}", ENABLE_VALIDATION ? "true" : "false");
#ifdef IOILIB_DEBUG
  mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
  mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
  auto inst = instance_holder_get_instance(mVkInstanceHolder);
  if (!load_vulkan_functions(inst)) {
    panic("Vulkan Library (libvulkan.so) not found. Note that OpenGL is not "
          "yet supported.");
  };

  VkWaylandSurfaceCreateInfoKHR createInfo = (VkWaylandSurfaceCreateInfoKHR){
      .sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .display = mDisplay,
      .surface = mSurface};

  PFN_vkCreateWaylandSurfaceKHR vkCreateWaylandSurfaceKHR =
      (PFN_vkCreateWaylandSurfaceKHR)vkGetInstanceProcAddr(
          inst, "vkCreateWaylandSurfaceKHR");

  VK_CMD(vkCreateWaylandSurfaceKHR(inst, &createInfo, NULL, &mVKSurface));

  apply_flags();

  wl_surface_commit(mSurface);
}

WaylandWindow::~WaylandWindow() {
  flush_display();

  auto inst = instance_holder_get_instance(mVkInstanceHolder);

  for (auto output : mOutputs) {
    delete output;
  }

  xdg_toplevel_destroy(mXDGTopLevel);
  xdg_surface_destroy(mXDGSurface);
  wl_surface_destroy(mSurface);

  flush_display();

  vkDestroySurfaceKHR(inst, mVKSurface, nullptr);

  vkDestroyInstance(inst, nullptr);
}

bool WaylandWindow::should_close() {
  // return running;
  return !running;
}

// vkb::Instance WaylandWindow::vkb() { return this->mVKBInst; }
VkInstance WaylandWindow::vk_instance() {
  return instance_holder_get_instance(this->mVkInstanceHolder);
};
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
  do {
    wl_display_dispatch_pending(mDisplay);
  } while (wl_display_prepare_read(mDisplay) != 0);

  wl_display_read_events(mDisplay);
  wl_display_dispatch_pending(mDisplay);

  this->gamepad_state_update();
}

void WaylandWindow::finish() {
  this->reset_state_map();

  mMouseWheelMove = Vec2(0, 0);
}

void WaylandWindow::apply_flags() {
  if (mFlags.fullscreenMode) {
    xdg_toplevel_set_fullscreen(mXDGTopLevel, get_current_output());
  } else {
    xdg_toplevel_unset_fullscreen(mXDGTopLevel);
  }
  if (mDecorationManager != nullptr) {
    if (mFlags.windowUndecorated) {
      zxdg_toplevel_decoration_v1_set_mode(
          mToplevelDecoration, ZXDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE);
    } else {
      zxdg_toplevel_decoration_v1_set_mode(
          mToplevelDecoration, ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE);
    }
  }
  if (mFlags.windowMaximized) {
    mLastKnownWidth = mWidth;
    mLastKnownHeight = mHeight;
    xdg_toplevel_set_maximized(mXDGTopLevel);
  }
  if (mFlags.windowMinimized) {
    mLastKnownWidth = mWidth;
    mLastKnownHeight = mHeight;
    xdg_toplevel_set_minimized(mXDGTopLevel);
  }
}

struct wl_output *WaylandWindow::get_current_output() {
  if (mOutputs.empty() || !mZoneManager) {
    return nullptr;
  } else {
    struct xx_zone_v1 *zone = nullptr;

    if (!mZoneItem) {
      mZoneItem = xx_zone_manager_v1_get_zone_item(mZoneManager, mXDGTopLevel);
      xx_zone_item_v1_add_listener(mZoneItem, &mZoneListener, this);
    }

    for (auto output : mOutputs) {
      zone = xx_zone_manager_v1_get_zone(mZoneManager, output->wl_output());
      xx_zone_v1_add_item(zone, mZoneItem);

      wl_surface_commit(mSurface);
      while (wl_display_dispatch(mDisplay) != -1 && !configured) {
      }

      if (mZonePosition.x < 0 || mZonePosition.y < 0 ||
          mZonePosition.x > output->width || mZonePosition.y > output->height) {
        xx_zone_v1_remove_item(zone, mZoneItem);
      } else {
        return output->wl_output();
      };
    }
  }
  return nullptr;
}
