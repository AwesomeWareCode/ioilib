#include "../window.hpp"
#include "ioilib/utils/print.hpp"

void WaylandWindow::set_window_min_size(int width, int height) {
  xdg_toplevel_set_min_size(mXDGTopLevel, width, height);
}
void WaylandWindow::set_window_max_size(int width, int height) {
  xdg_toplevel_set_max_size(mXDGTopLevel, width, height);
}
void WaylandWindow::set_window_size(int width, int height) {
  mWidth = width;
  mHeight = height;
}

Vec2 WaylandWindow::position() {
#ifdef IOILIB_KWINPP
  if (mKWinWindow) {
    auto geom = mKWinWindow->frameGeometry();
    return Vec2(geom.x(), geom.y());
  }
#endif

  /* joker's trick! this is never getting implemented by any compositor ever so
   * it's gonna return zero. */
  return mZonePosition;
}

void WaylandWindow::set_position(Vec2 pos) {
#ifdef IOILIB_KWINPP
  if (mKWinWindow) {
    auto geom = mKWinWindow->frameGeometry();
    geom.setX(pos.x);
    geom.setY(pos.y);
    mKWinWindow->setFrameGeometry(geom);
  }
#endif

  if (mZoneItem) {
    xx_zone_item_v1_set_position(mZoneItem, pos.x, pos.y);
  }
}
