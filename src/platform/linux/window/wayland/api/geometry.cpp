#include "../window.hpp"
#include "ioilib/utils/print.hpp"

// Vec2 WaylandWindow::get_window_position() {
//   panic("get_window_position unimplemented on wayland");
// }

void WaylandWindow::set_window_min_size(int width, int height) {
  xdg_toplevel_set_min_size(mXDGTopLevel, width, height);
}
void WaylandWindow::set_window_max_size(int width, int height) {
  xdg_toplevel_set_max_size(mXDGTopLevel, width, height);
}
void WaylandWindow::set_window_size(int width, int height) {
  mWidth = width;
  mHeight = height;
  println("resizing to {} {}", width, height);
}

// void WaylandWindow::set_window_position(Vec2 pos) {
//   panic("set_window_position is unsupported on wayland");
//   // But it could be, once this protocol reaches unstable!
//   //
//   https://gitlab.freedesktop.org/wayland/wayland-protocols/-/merge_requests/264
// }
