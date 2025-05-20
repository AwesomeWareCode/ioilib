#ifdef __linux__
#include "ioilib/utils/print.hpp"
#include "window.hpp"
#include <cstdio>
#include <wayland-client-protocol.h>

void WaylandWindow::seat_handle_capabilities(void *data, struct wl_seat *seat,
                                             uint32_t capabilities) {
  WaylandWindow *self = (WaylandWindow *)data;

  // If the wl_seat has the pointer capability, start listening to pointer
  // events
  if ((capabilities & WL_SEAT_CAPABILITY_POINTER) && !self->mPointer) {
    self->mPointer = wl_seat_get_pointer(seat);
    if (wl_pointer_add_listener(self->mPointer, &self->mPointerListener,
                                self) != 0) {
      println("pointer error");
    };
  } else if (!(capabilities & WL_SEAT_CAPABILITY_POINTER) && self->mPointer) {
    wl_pointer_destroy(self->mPointer);
    self->mPointer = NULL;
  }

  if ((capabilities & WL_SEAT_CAPABILITY_KEYBOARD) && !self->mKeyboard) {
    self->mKeyboard = wl_seat_get_keyboard(seat);
    wl_keyboard_add_listener(self->mKeyboard, &self->mKeyboardListener, self);
  } else if (!(capabilities & WL_SEAT_CAPABILITY_KEYBOARD) && self->mKeyboard) {
    wl_keyboard_destroy(self->mKeyboard);
    self->mKeyboard = NULL;
  }
}

void WaylandWindow::seat_name(void *data, struct wl_seat *seat,
                              const char *name) {}
#endif