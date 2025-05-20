#ifdef __linux__
#include "../window.hpp"
#include <stdexcept>
#include <vector>

bool WaylandWindow::is_fullscreen() {
  panic("is_fullscreen unimplemented on wayland");
}
bool WaylandWindow::is_hidden() { panic("is_hidden unimplemented on wayland"); }
bool WaylandWindow::is_minimized() {
  panic("is_minimized unimplemented on wayland");
}
bool WaylandWindow::is_maximized() {
  panic("is_maximized unimplemented on wayland");
}
bool WaylandWindow::is_focused() {
  panic("is_focused unimplemented on wayland");
}
void WaylandWindow::toggle_fullscreen() {
  panic("toggle_fullscreen unimplemented on wayland");
}
void WaylandWindow::toggle_borderless_windowed() {
  panic("toggle_borderless_windowed unimplemented on wayland");
}
void WaylandWindow::maximize() { panic("maximize unimplemented on wayland"); }
void WaylandWindow::minimize() { panic("minimize unimplemented on wayland"); }
void WaylandWindow::restore() { panic("restore unimplemented on wayland"); }
void WaylandWindow::set_window_icon(Image image) {
  panic("set_window_icon unimplemented on wayland");
}
void WaylandWindow::set_window_title(std::string title) {
  panic("set_window_title unimplemented on wayland");
}
void WaylandWindow::set_window_monitor(int monitor) {
  panic("set_window_monitor unimplemented on wayland");
}
void WaylandWindow::set_window_min_size(int width, int height) {
  panic("set_window_min_size unimplemented on wayland");
}
void WaylandWindow::set_window_max_size(int width, int height) {
  panic("set_window_max_size unimplemented on wayland");
}
void WaylandWindow::set_window_size(int width, int height) {
  panic("set_window_size unimplemented on wayland");
}
void WaylandWindow::set_window_opacity(float opacity) {
  panic("set_window_opacity unimplemented on wayland");
}
Vec2 WaylandWindow::get_window_position() {
  panic("get_window_position unimplemented on wayland");
}

std::vector<uint8_t> WaylandWindow::get_clipboard_contents() {
  panic("get_clipboard_contents unimplemented on wayland");
}
bool WaylandWindow::is_key_pressed(KeyboardKey key) {
  panic("is_key_pressed unimplemented on wayland");
}
bool WaylandWindow::is_key_pressed_repeat(KeyboardKey key) {
  panic("is_key_pressed_repeat unimplemented on wayland");
}
bool WaylandWindow::is_key_down(KeyboardKey key) {
  panic("is_key_down unimplemented on wayland");
}
bool WaylandWindow::is_key_released(KeyboardKey key) {
  panic("is_key_released unimplemented on wayland");
}
std::string WaylandWindow::get_key_name(KeyboardKey key) {
  panic("get_key_name unimplemented on wayland");
}
void WaylandWindow::set_exit_key(KeyboardKey key) {
  panic("set_exit_key unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_avaliable(int gamepad) {
  panic("is_gamepad_avaliable unimplemented on wayland");
}
std::string WaylandWindow::get_gamepad_name(int gamepad) {
  panic("get_gamepad_name unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_pressed(int gamepad,
                                              GamepadButton button) {
  panic("is_gamepad_button_pressed unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_down(int gamepad, GamepadButton button) {
  panic("is_gamepad_button_down unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_released(int gamepad,
                                               GamepadButton button) {
  panic("is_gamepad_button_released unimplemented on wayland");
};
int WaylandWindow::get_gamepad_axis_count(int gamepad) {
  panic("get_gamepad_axis_count unimplemented on wayland");
}
float WaylandWindow::get_gamepad_axis_movement(int gamepad, GamepadAxis axis) {
  panic("get_gamepad_axis_movement unimplemented on wayland");
}
void WaylandWindow::set_gamepad_vibration(int gamepad, float leftMotor,
                                          float rightMotor, float duration) {
  panic("set_gamepad_vibration unimplemented on wayland");
};
bool WaylandWindow::is_mouse_button_pressed(MouseButton button) {
  panic("is_mouse_button_pressed unimplemented on wayland");
}
bool WaylandWindow::is_mouse_button_down(MouseButton button) {
  panic("is_mouse_button_down unimplemented on wayland");
}
bool WaylandWindow::is_mouse_button_released(MouseButton button) {
  panic("is_mouse_button_released unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_position() {
  panic("get_mouse_position unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_delta() {
  panic("get_mouse_delta unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_wheel_move() {
  panic("get_mouse_wheel_move unimplemented on wayland");
}
void WaylandWindow::set_mouse_cursor(int cursor) {
  panic("set_mouse_cursor unimplemented on wayland");
}
Vec2 WaylandWindow::get_touch_position(int index) {
  panic("get_touch_position unimplemented on wayland");
}
int WaylandWindow::get_touch_point_id(int index) {
  panic("get_touch_point_id unimplemented on wayland");
}
int WaylandWindow::get_touch_point_count() {
  panic("get_touch_point_count unimplemented on wayland");
}
void WaylandWindow::take_screenshot(std::string fileName) {
  panic("vulkan renderer doesn't implement take_screenshot");
};
void WaylandWindow::open_url(std::string url) {
  panic("vulkan renderer doesn't implement open_url");
};
#endif