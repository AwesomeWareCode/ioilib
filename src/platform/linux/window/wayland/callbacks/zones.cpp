#include "../window.hpp"
#include <ioilib/utils/print.hpp>

void WaylandWindow::zones_frame_extents(void *data,
                                        struct xx_zone_item_v1 *xx_zone_item_v1,
                                        int32_t top, int32_t bottom,
                                        int32_t left, int32_t right) {
  ((WaylandWindow *)data)->mZonePosition = Vec2(top, left);
  ((WaylandWindow *)data)->mZoneWidth = Vec2(left + right, top + bottom);
  ((WaylandWindow *)data)->mZoneSetup = true;
};
void WaylandWindow::zones_position(void *data,
                                   struct xx_zone_item_v1 *xx_zone_item_v1,
                                   int32_t x, int32_t y) {
  ((WaylandWindow *)data)->mZonePosition = Vec2(x, y);
  ((WaylandWindow *)data)->mZoneSetup = true;
};
void WaylandWindow::zones_position_failed(
    void *data, struct xx_zone_item_v1 *xx_zone_item_v1) {
  println("\033[1;33m[WAYLAND]\033[0m Zone Position Failed");
};
void WaylandWindow::zones_closed(void *data,
                                 struct xx_zone_item_v1 *xx_zone_item_v1) {
  println("\033[1;33m[WAYLAND]\033[0m Zone Closed");
};
