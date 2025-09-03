#include <xcb/xproto.h>
#ifdef __linux__
#include "../window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <xcb/xcb_cursor.h>

bool X11Window::is_mouse_button_pressed(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_PRESSED) ==
         BITWISE_BUTTON_PRESSED;
}
bool X11Window::is_mouse_button_down(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_DOWN) ==
         BITWISE_BUTTON_DOWN;
}
bool X11Window::is_mouse_button_released(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_RELEASED) ==
         BITWISE_BUTTON_RELEASED;
}
Vec2 X11Window::get_mouse_position() { return mMousePosition; }
Vec2 X11Window::get_mouse_delta() { return mMouseDelta; }
Vec2 X11Window::get_mouse_wheel_move() { return mMouseWheelMove; }
void X11Window::set_mouse_cursor(MouseCursor cursor) {
  xcb_cursor_context_t *ctx;
  xcb_cursor_t xcursor = XCB_CURSOR_NONE;
  if (xcb_cursor_context_new(mConn, mScreen, &ctx) >= 0) {
    switch (cursor) {
    case MouseCursor::Default:
    case MouseCursor::Arrow:
      xcursor = xcb_cursor_load_cursor(ctx, "left_ptr");
      break;
    case MouseCursor::IBeam:
      xcursor = xcb_cursor_load_cursor(ctx, "xterm");
      break;
    case MouseCursor::Crosshair:
      xcursor = xcb_cursor_load_cursor(ctx, "tcross");
      break;
    case MouseCursor::PointingHand:
      xcursor = xcb_cursor_load_cursor(ctx, "hand2");
      break;
    case MouseCursor::ResizeEW:
      xcursor = xcb_cursor_load_cursor(ctx, "sb_h_double_arrow");
      break;
    case MouseCursor::ResizeNS:
      xcursor = xcb_cursor_load_cursor(ctx, "sb_v_double_arrow");
      break;
    case MouseCursor::ResizeNWSE:
    case MouseCursor::ResizeNESW:
    case MouseCursor::ResizeAll:
      xcursor = xcb_cursor_load_cursor(ctx, "fleur");
      break;
    case MouseCursor::NotAllowed:
      xcursor = xcb_cursor_load_cursor(ctx, "X_cursor");
      break;
    }

    xcb_cursor_context_free(ctx);
  }
  if (xcursor != XCB_CURSOR_NONE) {
    xcb_change_window_attributes(mConn, mWindow, XCB_CW_CURSOR, &xcursor);
  }
}
#endif