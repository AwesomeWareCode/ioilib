#include "ioilib/utils/print.hpp"
#ifdef __linux__
#include "../window.hpp"
#include "ioilib/types.hpp"
#include <cstdint>

bool WaylandWindow::is_mouse_button_pressed(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_PRESSED) ==
         BITWISE_BUTTON_PRESSED;
}
bool WaylandWindow::is_mouse_button_down(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_DOWN) ==
         BITWISE_BUTTON_DOWN;
}
bool WaylandWindow::is_mouse_button_released(MouseButton button) {
  return (mMouseButtonMap[(uint8_t)button] & BITWISE_BUTTON_RELEASED) ==
         BITWISE_BUTTON_RELEASED;
}
Vec2 WaylandWindow::get_mouse_position() { return mMousePosition; }
Vec2 WaylandWindow::get_mouse_delta() { return mMouseDelta; }
Vec2 WaylandWindow::get_mouse_wheel_move() { return mMouseWheelMove; }
void WaylandWindow::set_mouse_cursor(MouseCursor cursor) {
  // Only continue if the manager for cursor shapes isn't null.
  // if it is, then the WM doesn't support it, so we silently fail.
  if (this->mCursorShape == nullptr) {
    return;
  }

  wp_cursor_shape_device_v1 *device = wp_cursor_shape_manager_v1_get_pointer(
      this->mCursorShape, this->mPointer);

  switch (cursor) {
  case MouseCursor::Default:
  case MouseCursor::Arrow:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_DEFAULT);
    break;
  case MouseCursor::IBeam:
    wp_cursor_shape_device_v1_set_shape(device, mMouseEnterSerial,
                                        WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_TEXT);
    break;
  case MouseCursor::Crosshair:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_CROSSHAIR);
    break;
  case MouseCursor::PointingHand:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_POINTER);
    break;
  case MouseCursor::ResizeEW:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_EW_RESIZE);
    break;
  case MouseCursor::ResizeNS:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NS_RESIZE);
    break;
  case MouseCursor::ResizeNWSE:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NWSE_RESIZE);
    break;
  case MouseCursor::ResizeNESW:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NESW_RESIZE);
    break;
  case MouseCursor::ResizeAll: {
    // uint32_t device_version = wp_cursor_shape_device_v1_get_version(device);
    // println("{}", device_version);
    // if (device_version >= 2) {
    //   wp_cursor_shape_device_v1_set_shape(
    //       device, mMouseEnterSerial,
    //       WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_ALL_RESIZE);
    // } else {
    wp_cursor_shape_device_v1_set_shape(device, mMouseEnterSerial,
                                        WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_MOVE);
    // }
  } break;
  case MouseCursor::NotAllowed:
    wp_cursor_shape_device_v1_set_shape(
        device, mMouseEnterSerial, WP_CURSOR_SHAPE_DEVICE_V1_SHAPE_NOT_ALLOWED);
    break;
  }
}
#endif