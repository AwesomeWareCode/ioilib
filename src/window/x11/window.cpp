#ifdef __linux__
#include "window.hpp"
#include "../../renderer/vulkan/vulkan.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include <cstddef>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_xcb.h>
#include <xcb/xcb.h>
#include <xcb/xproto.h>

X11Window::X11Window(std::string title, WindowFlags flags) : mFlags(flags) {
  mConn = xcb_connect(NULL, NULL);

  const xcb_setup_t *setup = xcb_get_setup(mConn);
  xcb_screen_iterator_t iter = xcb_setup_roots_iterator(setup);
  xcb_screen_t *screen = iter.data;

  mWindow = xcb_generate_id(mConn);

  xcb_create_window(mConn, XCB_COPY_FROM_PARENT, mWindow, screen->root, 10, 10,
                    mWidth, mHeight, 10, XCB_WINDOW_CLASS_INPUT_OUTPUT,
                    screen->root_visual, 0, NULL);

  xcb_map_window(mConn, mWindow);

  xcb_flush(mConn);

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

  PFN_vkCreateXcbSurfaceKHR fpCreateXcbSurfaceKHR =
      (PFN_vkCreateXcbSurfaceKHR)vkGetInstanceProcAddr(mVKBInst,
                                                       "vkCreateXcbSurfaceKHR");
  if (!fpCreateXcbSurfaceKHR) {
    panic("Function pointer for vkCreateXcbSurfaceKHR not found.");
  }

  VkXcbSurfaceCreateInfoKHR info = {
      .sType = VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR,
      .connection = mConn,
      .window = mWindow,
  };

  if (fpCreateXcbSurfaceKHR(mVKBInst, &info, nullptr, &mVKSurface) !=
      VK_SUCCESS) {
    panic("Failed to create Vulkan surface from xcb");
  }
}

X11Window::~X11Window() { xcb_disconnect(mConn); }

int X11Window::width() { return mWidth; };
int X11Window::height() { return mHeight; };
WindowFlags X11Window::flags() { return mFlags; };
void X11Window::set_flags(WindowFlags flags) { mFlags = flags; };

bool X11Window::should_close() { return false; };

void X11Window::prepare() { mEvent = xcb_poll_for_event(mConn); };
void X11Window::finish() {};

vkb::Instance X11Window::vkb() { return mVKBInst; };
VkInstance X11Window::vk_instance() { return mVKBInst.instance; };
VkSurfaceKHR X11Window::vk_surface() { return mVKSurface; };

Renderer *X11Window::get_renderer() {
  auto r = new VulkanRenderer(this);
  r->init();
  return r;
};
#endif