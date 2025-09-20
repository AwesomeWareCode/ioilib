#include "ioilib/window.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "window.hpp"
#include <cassert>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <utility>
#include <vector>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_xcb.h>
#include <xcb/xcb.h>
#include <xcb/xcb_icccm.h>
#include <xcb/xproto.h>
#include <xkbcommon/xkbcommon-x11.h>
#include <xkbcommon/xkbcommon.h>

X11Window::X11Window(std::string title, WindowFlags flags, int width,
                     int height)
    : mFlags(flags), mWidth(width), mHeight(height) {
  mConn = xcb_connect(NULL, NULL);

  const xcb_setup_t *setup = xcb_get_setup(mConn);
  xcb_screen_iterator_t iter = xcb_setup_roots_iterator(setup);
  mScreen = iter.data;

  mSyms = xcb_key_symbols_alloc(mConn);

  mWindow = xcb_generate_id(mConn);
  mFlags = flags;

  int mask = XCB_CW_EVENT_MASK;
  int valwin[] = {XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_STRUCTURE_NOTIFY |
                  XCB_EVENT_MASK_KEY_PRESS | XCB_EVENT_MASK_BUTTON_PRESS |
                  XCB_EVENT_MASK_BUTTON_RELEASE | XCB_EVENT_MASK_BUTTON_MOTION |
                  XCB_EVENT_MASK_POINTER_MOTION | XCB_EVENT_MASK_KEY_RELEASE |
                  XCB_EVENT_MASK_KEYMAP_STATE};
  xcb_create_window(mConn, XCB_COPY_FROM_PARENT, mWindow, mScreen->root, 10, 10,
                    mWidth, mHeight, 10, XCB_WINDOW_CLASS_INPUT_OUTPUT,
                    mScreen->root_visual, mask, valwin);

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

  errno = 0;
  mXKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
  if (mXKBContext == nullptr) {
    panic("failure getting xkb context: {}", strerror(errno));
  }

  xkb_x11_setup_xkb_extension(
      mConn, XKB_X11_MIN_MAJOR_XKB_VERSION, XKB_X11_MIN_MINOR_XKB_VERSION,
      XKB_X11_SETUP_XKB_EXTENSION_NO_FLAGS, NULL, NULL, NULL, NULL);

  int32_t key_dev_id = xkb_x11_get_core_keyboard_device_id(mConn);
  if (key_dev_id == -1) {
    panic("failure getting keyboard device id: {}", strerror(errno));
  }

  mXKBKeymap = xkb_x11_keymap_new_from_device(mXKBContext, mConn, key_dev_id,
                                              XKB_KEYMAP_COMPILE_NO_FLAGS);
  mXKBState = xkb_x11_state_new_from_device(mXKBKeymap, mConn, key_dev_id);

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

  xcb_flush(mConn);
};
void X11Window::finish() {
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
  xcb_flush(mConn);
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
    switch (press->detail) {
    case XCB_BUTTON_INDEX_1:
      mMouseButtonMap[(uint32_t)MouseButton::Left] |= BITWISE_BUTTON_PRESSED;
      mMouseButtonMap[(uint32_t)MouseButton::Left] |= BITWISE_BUTTON_DOWN;
      break;
    case XCB_BUTTON_INDEX_2:
      mMouseButtonMap[(uint32_t)MouseButton::Middle] |= BITWISE_BUTTON_PRESSED;
      mMouseButtonMap[(uint32_t)MouseButton::Middle] |= BITWISE_BUTTON_DOWN;
      break;
    case XCB_BUTTON_INDEX_3:
      mMouseButtonMap[(uint32_t)MouseButton::Right] |= BITWISE_BUTTON_PRESSED;
      mMouseButtonMap[(uint32_t)MouseButton::Right] |= BITWISE_BUTTON_DOWN;
      break;
    case XCB_BUTTON_INDEX_4:
      mMouseWheelMove.x = -10;
      break;
    case XCB_BUTTON_INDEX_5:
      mMouseWheelMove.x = 10;
      break;
    }
    break;
  }
  case XCB_BUTTON_RELEASE: {
    xcb_button_press_event_t *press = (xcb_button_press_event_t *)mEvent;
    switch (press->detail) {
    case XCB_BUTTON_INDEX_1:
      mMouseButtonMap[(uint32_t)MouseButton::Left] = BITWISE_BUTTON_RELEASED;
      break;
    case XCB_BUTTON_INDEX_2:
      mMouseButtonMap[(uint32_t)MouseButton::Middle] = BITWISE_BUTTON_RELEASED;
      break;
    case XCB_BUTTON_INDEX_3:
      mMouseButtonMap[(uint32_t)MouseButton::Right] = BITWISE_BUTTON_RELEASED;
      break;
    case XCB_BUTTON_INDEX_4:
      // mMouseWheelMove.x = 0;
      break;
    case XCB_BUTTON_INDEX_5:
      // mMouseWheelMove.x = 0;
      break;
    }
    break;
  }
  case XCB_CLIENT_MESSAGE:

    break;
  case XCB_MOTION_NOTIFY: {
    xcb_motion_notify_event_t *motion = (xcb_motion_notify_event_t *)mEvent;
    {
      auto mx = motion->event_x;
      auto my = motion->event_y;
      this->mMouseDelta.x = this->mMousePosition.x - mx;
      this->mMouseDelta.y = this->mMousePosition.y - my;
      this->mMousePosition.x = mx;
      this->mMousePosition.y = my;
    }
    break;
  }
  case XCB_KEYMAP_NOTIFY: {
    xcb_keymap_notify_event_t *ev = (xcb_keymap_notify_event_t *)mEvent;
  }
  case XCB_KEY_PRESS: {
    xcb_key_press_event_t *ev = (xcb_key_press_event_t *)mEvent;

    auto keycode = ev->detail;

    auto layout = xkb_state_key_get_layout(this->mXKBState, keycode);
    auto level =
        xkb_keymap_num_levels_for_key(this->mXKBKeymap, keycode, layout) - 1;
    const xkb_keysym_t *syms_out;
    xkb_keymap_key_get_syms_by_level(this->mXKBKeymap, keycode, layout, level,
                                     &syms_out);
    if (syms_out == NULL) {
      return;
    }

    xcb_keysym_t sym = syms_out[0];
    if (!sym) {
      println("key press: couldn't translate keycode {}", ev->detail);
    } else {
      mKeyStateMap.insert_or_assign(sym, 0b011);
    }
    break;
  }
  case XCB_KEY_RELEASE: {
    xcb_key_release_event_t *ev = (xcb_key_release_event_t *)mEvent;
    auto keycode = ev->detail;

    auto layout = xkb_state_key_get_layout(this->mXKBState, keycode);
    auto level =
        xkb_keymap_num_levels_for_key(this->mXKBKeymap, keycode, layout) - 1;
    const xkb_keysym_t *syms_out;
    xkb_keymap_key_get_syms_by_level(this->mXKBKeymap, keycode, layout, level,
                                     &syms_out);
    if (syms_out == NULL) {
      return;
    }

    xcb_keysym_t sym = syms_out[0];
    if (!sym) {
      println("key release: couldn't translate keycode {}", ev->detail);
    } else {
      mKeyStateMap.insert_or_assign(sym, 0b100);
    }
    break;
  }
  case XCB_CONFIGURE_NOTIFY: {
    const xcb_configure_notify_event_t *config =
        (const xcb_configure_notify_event_t *)mEvent;

    mWidth = config->width;
    mHeight = config->height;
    println("CONFIGURE {}, {}", config->width, config->height);
  } break;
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