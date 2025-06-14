#include "ioilib/types.hpp"
#include <iterator>
#include <utility>
#include <vector>
#include <xcb/xcb_icccm.h>
#ifdef __linux__
#include "../../renderer/vulkan/vulkan.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include "window.hpp"
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_xcb.h>
#include <xcb/xcb.h>
#include <xcb/xproto.h>

X11Window::X11Window(std::string title, WindowFlags flags, int width,
                     int height)
    : mFlags(flags), mWidth(width), mHeight(height) {
  mConn = xcb_connect(NULL, NULL);

  const xcb_setup_t *setup = xcb_get_setup(mConn);
  xcb_screen_iterator_t iter = xcb_setup_roots_iterator(setup);
  xcb_screen_t *screen = iter.data;

  mSyms = xcb_key_symbols_alloc(mConn);

  mWindow = xcb_generate_id(mConn);
  mFlags = flags;

  int mask = XCB_CW_EVENT_MASK;
  int valwin[] = {XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_KEY_PRESS |
                  XCB_EVENT_MASK_KEY_RELEASE};
  xcb_create_window(mConn, XCB_COPY_FROM_PARENT, mWindow, screen->root, 10, 10,
                    mWidth, mHeight, 10, XCB_WINDOW_CLASS_INPUT_OUTPUT,
                    screen->root_visual, mask, valwin);

  xcb_map_window(mConn, mWindow);

  xcb_flush(mConn);

  // if the window isn't resizable, make it not
  if (!mFlags.windowResizable) {
    xcb_size_hints_t hints = {};

    xcb_icccm_size_hints_set_min_size(&hints, mWidth, mHeight);
    xcb_icccm_size_hints_set_max_size(&hints, mWidth, mHeight);

    xcb_icccm_set_wm_normal_hints(mConn, mWindow, &hints);

    xcb_flush(mConn);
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

  VkResult res;
  if ((res = fpCreateXcbSurfaceKHR(mVKBInst, &info, nullptr, &mVKSurface)) !=
      VK_SUCCESS) {
    panic("Failed to create Vulkan surface from xcb: {}", string_VkResult(res));
  }
}

X11Window::~X11Window() {
  xcb_key_symbols_free(mSyms);
  xcb_disconnect(mConn);
}

int X11Window::width() { return mWidth; };
int X11Window::height() { return mHeight; };
WindowFlags X11Window::flags() { return mFlags; };
void X11Window::set_flags(WindowFlags flags) { mFlags = flags; };

bool X11Window::should_close() { return false; };

void X11Window::prepare() {
  assert(mConn != nullptr);

  while ((mEvent = xcb_poll_for_event(mConn))) {
    this->event_handle(mEvent->response_type & ~0x80);
  }
};
void X11Window::finish() {
  if (mKeyStateMap.empty()) {
    return;
  }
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
};

void X11Window::event_handle(uint8_t ev_type) {
  int ev = mEvent->response_type & ~0x80;
  switch (ev) {
  case XCB_EXPOSE: {
    xcb_expose_event_t *expose = (xcb_expose_event_t *)mEvent;

    mPosition.x = expose->x;
    mPosition.y = expose->y;
    mWidth = expose->width;
    mHeight = expose->height;
    break;
  }
  case XCB_BUTTON_PRESS: {
    xcb_button_press_event_t *press = (xcb_button_press_event_t *)mEvent;
    break;
  }
  case XCB_KEY_PRESS: {
    xcb_key_press_event_t *ev = (xcb_key_press_event_t *)mEvent;
    xcb_keysym_t sym = xcb_key_press_lookup_keysym(mSyms, ev, 0);
    if (!sym) {
      println("key press: couldn't translate keycode {}", ev->detail);
    } else {
      mKeyStateMap.insert_or_assign(sym, 0b011);
    }
    break;
  }
  case XCB_KEY_RELEASE: {
    xcb_key_release_event_t *ev = (xcb_key_release_event_t *)mEvent;
    xcb_keysym_t sym = xcb_key_release_lookup_keysym(mSyms, ev, 0);
    if (!sym) {
      println("key release: couldn't translate keycode {}", ev->detail);
    } else {
      mKeyStateMap.insert_or_assign(sym, 0b100);
    }
    break;
  }

  case XCB_GE_GENERIC: {
    // xcb_ge_generic_event_t *generic = (xcb_ge_generic_event_t *)mEvent;
    // this->event_handle(generic->response_type & 0x80);
    break;
  }
    /* Unknown event type, ignore it */
  default:
    if (ev != 0) {
      println("got event {}", ev);
    }
    break;
  }
}

vkb::Instance X11Window::vkb() { return mVKBInst; };
VkInstance X11Window::vk_instance() { return mVKBInst.instance; };
VkSurfaceKHR X11Window::vk_surface() { return mVKSurface; };

Renderer *X11Window::get_renderer(size_t idx) {
  auto r = new VulkanRenderer(this);
  r->init(idx);
  return r;
};
#endif