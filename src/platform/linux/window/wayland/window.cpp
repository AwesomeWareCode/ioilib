#include "window.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"
#include "../../../../renderer/vulkan/vulkan_functions.h"
#include "../xkb.h"
#include "ioilib/types.hpp"
#include "ioilib/utils/format.hpp"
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

bool WaylandWindow::mAlreadyInitialized = false;

static bool replace(std::string &str, const std::string &from,
                    const std::string &to) {
  size_t start_pos = str.find(from);
  if (start_pos == std::string::npos)
    return false;
  str.replace(start_pos, from.length(), to);
  return true;
}

WaylandWindow::WaylandWindow(std::string title, WindowFlags flags, int width,
                             int height) {
  mAlreadyInitialized = true;

  mFlags = flags;
  mWidth = width;
  mHeight = height;

  std::string app_id_suffix = title;
  replace(app_id_suffix, " ", "_");
  std::string app_id =
      format("ioilib_app_{}_{}", app_id_suffix.c_str(),
             std::chrono::system_clock::now().time_since_epoch().count());

#ifdef IOILIB_KWINPP
  /* if we access to kwin scripting get the window movement shit in */
  if (!kwinpp::get_exception().has_value()) {
    KWin::workspace.onWindowAdded([=, this](KWin::Window *win) {
      if (win->resourceClass().find(app_id) != std::string::npos) {
        if (mKWinWindow == nullptr) {
          mKWinWindow = win;
        }
      }
    });
  } else {
    println("kwinpp not avaliable: {}",
            kwinpp::get_exception().value().c_str());
  }
#endif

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
  xdg_toplevel_set_app_id(mXDGTopLevel, app_id.c_str());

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

  // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif

  println("debug build: {}", ENABLE_VALIDATION ? "true" : "false");
  mVkInst = vk_instantiate();
  if (!mVkInst) {
    println("[WARNING] Will be using OpenGL.");
    mHasVulkan = false;
  };

  if (mHasVulkan) {
    VkWaylandSurfaceCreateInfoKHR createInfo = (VkWaylandSurfaceCreateInfoKHR){
        .sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
        .pNext = NULL,
        .flags = 0,
        .display = mDisplay,
        .surface = mSurface};

    PFN_vkCreateWaylandSurfaceKHR vkCreateWaylandSurfaceKHR =
        (PFN_vkCreateWaylandSurfaceKHR)vkGetInstanceProcAddr(
            mVkInst, "vkCreateWaylandSurfaceKHR");

    VK_CMD(vkCreateWaylandSurfaceKHR(mVkInst, &createInfo, NULL, &mVKSurface));
  }

  apply_flags();

  wl_surface_commit(mSurface);
}

WaylandWindow::~WaylandWindow() {
  flush_display();

  for (auto output : mOutputs) {
    delete output;
  }

  xdg_toplevel_destroy(mXDGTopLevel);
  xdg_surface_destroy(mXDGSurface);
  wl_surface_destroy(mSurface);

  flush_display();

  vkDestroySurfaceKHR(mVkInst, mVKSurface, nullptr);

  vkDestroyInstance(mVkInst, nullptr);
}

bool WaylandWindow::should_close() {
  // return running;
  return !running;
}

// vkb::Instance WaylandWindow::vkb() { return this->mVKBInst; }
VkInstance WaylandWindow::vk_instance() { return mVkInst; };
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

bool WaylandWindow::gl_setup() {
  EGLint numConfigs;
  EGLint majorVersion;
  EGLint minorVersion;
  EGLContext context;
  EGLint fbAttribs[] = {EGL_SURFACE_TYPE,
                        EGL_WINDOW_BIT,
                        EGL_RENDERABLE_TYPE,
                        EGL_OPENGL_ES2_BIT,
                        EGL_RED_SIZE,
                        8,
                        EGL_GREEN_SIZE,
                        8,
                        EGL_BLUE_SIZE,
                        8,
                        EGL_ALPHA_SIZE,
                        mFlags.windowTransparent ? 8 : 0,
                        EGL_DEPTH_SIZE,
                        24,
                        EGL_RENDERABLE_TYPE,
                        EGL_OPENGL_BIT,
                        EGL_NONE};
  EGLint contextAttribs[] = {EGL_CONTEXT_CLIENT_VERSION,
                             1,
                             EGL_CONTEXT_MAJOR_VERSION,
                             1,
                             EGL_CONTEXT_MINOR_VERSION,
                             1,
                             EGL_NONE};
  EGLDisplay display;

  mGLLib = dlopen("libEGL.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!mGLLib) {
    printf("Could not load OpenGL backend! libEGL.so missing.\n");
    return 1;
  }
  mWaylandGLLib = dlopen("libwayland-egl.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!mGLLib) {
    printf("Could not load OpenGL backend! libwayland-egl.so "
           "missing.\n");
    return 1;
  }
#define EGL_FUNC(x)                                                            \
  m_##x = (typeof(m_##x))dlsym(mGLLib, #x);                                    \
  if (!m_##x) {                                                                \
    printf("Could not load OpenGL backend! " #x " missing.\n");                \
    return 1;                                                                  \
  };
#define WAYLAND_EGL_FUNC(x)                                                    \
  m_##x = (typeof(m_##x))dlsym(mWaylandGLLib, #x);                             \
  if (!m_##x) {                                                                \
    printf("Could not load OpenGL backend! " #x " missing.\n");                \
    return 1;                                                                  \
  };
  EGL_FUNC(eglGetConfigs)
  EGL_FUNC(eglInitialize)
  EGL_FUNC(eglCreateContext)
  EGL_FUNC(eglMakeCurrent)
  EGL_FUNC(eglGetProcAddress)
  EGL_FUNC(eglSwapBuffers)
  EGL_FUNC(eglSwapInterval)
  EGL_FUNC(eglGetError)
  EGL_FUNC(eglBindAPI)
  EGL_FUNC(eglGetDisplay)
  EGL_FUNC(eglCreateWindowSurface)
  EGL_FUNC(eglChooseConfig)
  WAYLAND_EGL_FUNC(wl_egl_window_create)
  WAYLAND_EGL_FUNC(wl_egl_window_resize)

#define eglGetConfigs m_eglGetConfigs
#define eglInitialize m_eglInitialize
#define eglCreateContext m_eglCreateContext
#define eglMakeCurrent m_eglMakeCurrent
#define eglGetProcAddress m_eglGetProcAddress
#define eglSwapBuffers m_eglSwapBuffers
#define eglSwapInterval m_eglSwapInterval
#define eglGetError m_eglGetError
#define wl_egl_window_create m_wl_egl_window_create
#define eglBindAPI m_eglBindAPI
#define eglGetDisplay m_eglGetDisplay
#define wl_egl_window_resize m_wl_egl_window_resize
#define eglCreateWindowSurface m_eglCreateWindowSurface
#define eglChooseConfig m_eglChooseConfig

  display = eglGetDisplay((EGLNativeDisplayType)mDisplay);
  if (display == EGL_NO_DISPLAY) {
    printf("ERROR: eglGetDisplay, %0X\n", eglGetError());
    return false;
  }
  /* Initialize EGL */
  if (!eglInitialize(display, &majorVersion, &minorVersion)) {
    printf("ERROR: eglInitialize, %0X\n", eglGetError());
    return false;
  }

  /* Get configs */
  if ((eglGetConfigs(display, NULL, 0, &numConfigs) != EGL_TRUE) ||
      (numConfigs == 0)) {
    printf("ERROR: eglGetConfigs, %0X\n", eglGetError());
    return false;
  }

  /* Choose config */
  if ((eglChooseConfig(display, fbAttribs, &mEGLConfig, 1, &numConfigs) !=
       EGL_TRUE) ||
      (numConfigs != 1)) {
    printf("ERROR: eglChooseConfig, %0X\n", eglGetError());
    return false;
  }

  eglBindAPI(EGL_OPENGL_API);

  /* Create a GL context */
  context =
      eglCreateContext(display, mEGLConfig, EGL_NO_CONTEXT, contextAttribs);
  if (context == EGL_NO_CONTEXT) {
    printf("ERROR: eglCreateContext, %0X\n", eglGetError());
    return false;
  }

  mEGLDisplay = display;
  mEGLContext = context;
  mEGLSurface = EGL_NO_SURFACE;

  /* The window surface is created on the first gl_make_current, since the
   * window is usually resized between now and the first frame and the first
   * buffer EGL hands out would otherwise be stuck at the initial size (and the
   * compositor would then configure us back to it). Until then, the context is
   * made current without a surface so the renderer can still set things up. */
  if (!eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, context)) {
    /* no surfaceless context support, so create the surface now */
    if (!gl_create_surface()) {
      return false;
    }
    if (!eglMakeCurrent(display, mEGLSurface, mEGLSurface, context)) {
      printf("ERROR: eglMakeCurrent (setup): %0X\n", eglGetError());
    }
  }

  // Disable before committing until the GL backend is done
  return true;
}

bool WaylandWindow::gl_create_surface() {
  mEGLWindowNative = (EGLNativeWindowType)m_wl_egl_window_create(
      mSurface, mWidth, mHeight);
  if (!mEGLWindowNative) {
    printf("ERROR: wl_egl_window_create, EGL_NO_SURFACE\n");
    return false;
  }
  mEGLWidth = mWidth;
  mEGLHeight = mHeight;

  mEGLSurface = m_eglCreateWindowSurface(mEGLDisplay, mEGLConfig,
                                         mEGLWindowNative, NULL);
  if (mEGLSurface == EGL_NO_SURFACE) {
    printf("ERROR: eglCreateWindowSurface, %0X\n", m_eglGetError());
    return false;
  }
  return true;
}

void WaylandWindow::gl_swap_buffers() {
  m_eglSwapInterval(mEGLDisplay, 0);
  m_eglSwapBuffers(mEGLDisplay, mEGLSurface);
};
void WaylandWindow::gl_make_current() {
  if (mEGLSurface == EGL_NO_SURFACE) {
    gl_create_surface();
  } else if (mEGLWidth != mWidth || mEGLHeight != mHeight) {
    // the window may have been resized since the EGL window was created
    // (either by us or by the compositor), so keep the EGL buffer in sync.
    m_wl_egl_window_resize((struct wl_egl_window *)mEGLWindowNative, mWidth,
                           mHeight, 0, 0);
    mEGLWidth = mWidth;
    mEGLHeight = mHeight;
  }
  m_eglMakeCurrent(mEGLDisplay, mEGLSurface, mEGLSurface, mEGLContext);
};
