#include "../window.hpp"
#include <stdexcept>
#include <vector>

bool WaylandWindow::is_fullscreen() {
  throw std::runtime_error("is_fullscreen unimplemented on wayland");
}
bool WaylandWindow::is_hidden() {
  throw std::runtime_error("is_hidden unimplemented on wayland");
}
bool WaylandWindow::is_minimized() {
  throw std::runtime_error("is_minimized unimplemented on wayland");
}
bool WaylandWindow::is_maximized() {
  throw std::runtime_error("is_maximized unimplemented on wayland");
}
bool WaylandWindow::is_focused() {
  throw std::runtime_error("is_focused unimplemented on wayland");
}
void WaylandWindow::toggle_fullscreen() {
  throw std::runtime_error("toggle_fullscreen unimplemented on wayland");
}
void WaylandWindow::toggle_borderless_windowed() {
  throw std::runtime_error(
      "toggle_borderless_windowed unimplemented on wayland");
}
void WaylandWindow::maximize() {
  throw std::runtime_error("maximize unimplemented on wayland");
}
void WaylandWindow::minimize() {
  throw std::runtime_error("minimize unimplemented on wayland");
}
void WaylandWindow::restore() {
  throw std::runtime_error("restore unimplemented on wayland");
}
void WaylandWindow::set_window_icon(Image image) {
  throw std::runtime_error("set_window_icon unimplemented on wayland");
}
void WaylandWindow::set_window_title(std::string title) {
  throw std::runtime_error("set_window_title unimplemented on wayland");
}
void WaylandWindow::set_window_monitor(int monitor) {
  throw std::runtime_error("set_window_monitor unimplemented on wayland");
}
void WaylandWindow::set_window_min_size(int width, int height) {
  throw std::runtime_error("set_window_min_size unimplemented on wayland");
}
void WaylandWindow::set_window_max_size(int width, int height) {
  throw std::runtime_error("set_window_max_size unimplemented on wayland");
}
void WaylandWindow::set_window_size(int width, int height) {
  throw std::runtime_error("set_window_size unimplemented on wayland");
}
void WaylandWindow::set_window_opacity(float opacity) {
  throw std::runtime_error("set_window_opacity unimplemented on wayland");
}
Vec2 WaylandWindow::get_window_position() {
  throw std::runtime_error("get_window_position unimplemented on wayland");
}

std::vector<uint8_t> WaylandWindow::get_clipboard_contents() {
  throw std::runtime_error("get_clipboard_contents unimplemented on wayland");
}
bool WaylandWindow::is_key_pressed(KeyboardKey key) {
  throw std::runtime_error("is_key_pressed unimplemented on wayland");
}
bool WaylandWindow::is_key_pressed_repeat(KeyboardKey key) {
  throw std::runtime_error("is_key_pressed_repeat unimplemented on wayland");
}
bool WaylandWindow::is_key_down(KeyboardKey key) {
  throw std::runtime_error("is_key_down unimplemented on wayland");
}
bool WaylandWindow::is_key_released(KeyboardKey key) {
  throw std::runtime_error("is_key_released unimplemented on wayland");
}
std::string WaylandWindow::get_key_name(KeyboardKey key) {
  throw std::runtime_error("get_key_name unimplemented on wayland");
}
void WaylandWindow::set_exit_key(KeyboardKey key) {
  throw std::runtime_error("set_exit_key unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_avaliable(int gamepad) {
  throw std::runtime_error("is_gamepad_avaliable unimplemented on wayland");
}
std::string WaylandWindow::get_gamepad_name(int gamepad) {
  throw std::runtime_error("get_gamepad_name unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_pressed(int gamepad,
                                              GamepadButton button) {
  throw std::runtime_error(
      "is_gamepad_button_pressed unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_down(int gamepad, GamepadButton button) {
  throw std::runtime_error("is_gamepad_button_down unimplemented on wayland");
}
bool WaylandWindow::is_gamepad_button_released(int gamepad,
                                               GamepadButton button) {
  throw std::runtime_error(
      "is_gamepad_button_released unimplemented on wayland");
};
int WaylandWindow::get_gamepad_axis_count(int gamepad) {
  throw std::runtime_error("get_gamepad_axis_count unimplemented on wayland");
}
float WaylandWindow::get_gamepad_axis_movement(int gamepad, GamepadAxis axis) {
  throw std::runtime_error(
      "get_gamepad_axis_movement unimplemented on wayland");
}
void WaylandWindow::set_gamepad_vibration(int gamepad, float leftMotor,
                                          float rightMotor, float duration) {
  throw std::runtime_error("set_gamepad_vibration unimplemented on wayland");
};
bool WaylandWindow::is_mouse_button_pressed(MouseButton button) {
  throw std::runtime_error("is_mouse_button_pressed unimplemented on wayland");
}
bool WaylandWindow::is_mouse_button_down(MouseButton button) {
  throw std::runtime_error("is_mouse_button_down unimplemented on wayland");
}
bool WaylandWindow::is_mouse_button_released(MouseButton button) {
  throw std::runtime_error("is_mouse_button_released unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_position() {
  throw std::runtime_error("get_mouse_position unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_delta() {
  throw std::runtime_error("get_mouse_delta unimplemented on wayland");
}
Vec2 WaylandWindow::get_mouse_wheel_move() {
  throw std::runtime_error("get_mouse_wheel_move unimplemented on wayland");
}
void WaylandWindow::set_mouse_cursor(int cursor) {
  throw std::runtime_error("set_mouse_cursor unimplemented on wayland");
}
Vec2 WaylandWindow::get_touch_position(int index) {
  throw std::runtime_error("get_touch_position unimplemented on wayland");
}
int WaylandWindow::get_touch_point_id(int index) {
  throw std::runtime_error("get_touch_point_id unimplemented on wayland");
}
int WaylandWindow::get_touch_point_count() {
  throw std::runtime_error("get_touch_point_count unimplemented on wayland");
}
void WaylandWindow::take_screenshot(std::string fileName) {
  throw std::runtime_error("vulkan renderer doesn't implement take_screenshot");
};
void WaylandWindow::open_url(std::string url) {
  throw std::runtime_error("vulkan renderer doesn't implement open_url");
};