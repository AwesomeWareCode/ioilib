#include "../window.hpp"
#include "ioilib/types.hpp"
#include <ioilib/utils/panic.hpp>
#include <cstdint>
#include <linux/input-event-codes.h>

// For Linux we only support clang which allows this.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc99-designator"
static const MouseButton mouseButtonTranslation[7] = {
    [BTN_LEFT - 272] = MouseButton::Left,
    [BTN_RIGHT - 272] = MouseButton::Right,
    [BTN_MIDDLE - 272] = MouseButton::Middle,
    [BTN_SIDE - 272] = MouseButton::Side,
    [BTN_EXTRA - 272] = MouseButton::Extra,
    [BTN_FORWARD - 272] = MouseButton::Forward,
    [BTN_BACK - 272] = MouseButton::Back,
};

void WaylandWindow::pointer_button(void *data, struct wl_pointer *pointer,
                                   uint32_t serial, uint32_t time,
                                   uint32_t button, uint32_t state) {
  WaylandWindow *self = (WaylandWindow *)data;

  MouseButton mouseButton = mouseButtonTranslation[button - 272];

  if (state == WL_POINTER_BUTTON_STATE_PRESSED) {
    self->mouseButtonMap[(uint8_t)mouseButton] |= BITWISE_BUTTON_PRESSED;
    self->mouseButtonMap[(uint8_t)mouseButton] |= BITWISE_BUTTON_DOWN;
  }
  if (state == WL_POINTER_BUTTON_STATE_RELEASED) {
    self->mouseButtonMap[(uint8_t)mouseButton] = BITWISE_BUTTON_RELEASED;
  }
}

void WaylandWindow::pointer_enter(void *data, struct wl_pointer *,
                                  uint32_t serial, struct wl_surface *,
                                  wl_fixed_t x, wl_fixed_t y) {
  WaylandWindow *self = (WaylandWindow *)data;
  self->mMouseEnterSerial = serial;
  self->mMousePosition.x = wl_fixed_to_double(x);
  self->mMousePosition.y = wl_fixed_to_double(y);
  self->mMouseDelta.x = 0;
  self->mMouseDelta.y = 0;
}

void WaylandWindow::pointer_leave(void *data, struct wl_pointer *,
                                  uint32_t serial, struct wl_surface *) {
  WaylandWindow *self = (WaylandWindow *)data;
  self->mMouseDelta.x = 0;
  self->mMouseDelta.y = 0;
}

void WaylandWindow::pointer_motion(void *data, struct wl_pointer *, uint32_t,
                                   wl_fixed_t x, wl_fixed_t y) {
  WaylandWindow *self = (WaylandWindow *)data;
  auto mx = wl_fixed_to_double(x);
  auto my = wl_fixed_to_double(y);
  self->mMouseDelta.x = self->mMousePosition.x - mx;
  self->mMouseDelta.y = self->mMousePosition.y - my;
  self->mMousePosition.x = mx;
  self->mMousePosition.y = my;
}

void WaylandWindow::pointer_axis(void *data, struct wl_pointer *, uint32_t,
                                 uint32_t axis, wl_fixed_t num) {
  WaylandWindow *self = (WaylandWindow *)data;
  switch ((wl_pointer_axis)axis) {
  case WL_POINTER_AXIS_VERTICAL_SCROLL:
    self->mMouseWheelMove.y = wl_fixed_to_double(num);
    break;
  case WL_POINTER_AXIS_HORIZONTAL_SCROLL:
    self->mMouseWheelMove.x = wl_fixed_to_double(num);
    break;
  };
}
