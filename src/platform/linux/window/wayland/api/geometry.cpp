#include "../window.hpp"
#include "ioilib/utils/print.hpp"

Vec2 WaylandWindow::position() { return mZonePosition; }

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

void WaylandWindow::set_position(Vec2 pos) {
  if (mZoneItem) {
    xx_zone_item_v1_set_position(mZoneItem, pos.x, pos.y);
  }
}
