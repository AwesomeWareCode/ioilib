#include <cstdio>
#include <ioilib/gamepad.hpp>
typedef Gamepad *il_gamepad;

extern "C" {
bool il_gamepad_is_connected(il_gamepad g) { return g->is_connected(); };
void il_gamepad_name(il_gamepad g, char *buf) {
  snprintf(buf, 255, "%s", g->name().c_str());
};
bool il_gamepad_is_button_pressed(il_gamepad g, GamepadButton button) {
  return g->is_button_pressed(button);
};
bool il_gamepad_is_button_down(il_gamepad g, GamepadButton button) {
  return g->is_button_down(button);
};
bool il_gamepad_is_button_released(il_gamepad g, GamepadButton button) {
  return g->is_button_released(button);
};
bool il_gamepad_axis_movement(il_gamepad g, GamepadAxis axis) {
  return g->axis_movement(axis);
};
void il_gamepad_set_vibration(il_gamepad g, float weak, float strong,
                              uint32_t ms) {
  g->set_vibration(weak, strong, ms);
}
void il_gamepad_drop(il_gamepad g) { delete g; };
}
