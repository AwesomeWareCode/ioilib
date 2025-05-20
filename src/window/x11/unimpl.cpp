#ifdef __linux__
#include "window.hpp"

bool X11Window::is_fullscreen() { panic("unimplemented"); };
bool X11Window::is_hidden() { panic("unimplemented"); };
bool X11Window::is_minimized() { panic("unimplemented"); };
bool X11Window::is_maximized() { panic("unimplemented"); };
bool X11Window::is_focused() { panic("unimplemented"); };
void X11Window::toggle_fullscreen() { panic("unimplemented"); };
void X11Window::toggle_borderless_windowed() { panic("unimplemented"); };
void X11Window::maximize() { panic("unimplemented"); };
void X11Window::minimize() { panic("unimplemented"); };
void X11Window::restore() { panic("unimplemented"); };
void X11Window::set_window_icon(Image image) { panic("unimplemented"); };
void X11Window::set_window_title(std::string title) { panic("unimplemented"); };
void X11Window::set_window_monitor(int monitor) { panic("unimplemented"); };
void X11Window::set_window_min_size(int width, int height) {
  panic("unimplemented");
};
void X11Window::set_window_max_size(int width, int height) {
  panic("unimplemented");
};
void X11Window::set_window_size(int width, int height) {
  panic("unimplemented");
};
void X11Window::set_window_opacity(float opacity) { panic("unimplemented"); };
Vec2 X11Window::get_window_position() { panic("unimplemented"); };
std::vector<uint8_t> X11Window::get_clipboard_contents() {
  panic("unimplemented");
};
bool X11Window::is_key_pressed(KeyboardKey key) { panic("unimplemented"); };
bool X11Window::is_key_pressed_repeat(KeyboardKey key) {
  panic("unimplemented");
};
bool X11Window::is_key_down(KeyboardKey key) { panic("unimplemented"); };
bool X11Window::is_key_released(KeyboardKey key) { panic("unimplemented"); };
std::string X11Window::get_key_name(KeyboardKey key) {
  panic("unimplemented");
};
void X11Window::set_exit_key(KeyboardKey key) { panic("unimplemented"); };
bool X11Window::is_gamepad_avaliable(int gamepad) { panic("unimplemented"); };
std::string X11Window::get_gamepad_name(int gamepad) {
  panic("unimplemented");
};
bool X11Window::is_gamepad_button_pressed(int gamepad, GamepadButton button) {
  panic("unimplemented");
};
bool X11Window::is_gamepad_button_down(int gamepad, GamepadButton button) {
  panic("unimplemented");
};
bool X11Window::is_gamepad_button_released(int gamepad, GamepadButton button) {
  panic("unimplemented");
};
int X11Window::get_gamepad_axis_count(int gamepad) { panic("unimplemented"); };
float X11Window::get_gamepad_axis_movement(int gamepad, GamepadAxis axis) {
  panic("unimplemented");
};
void X11Window::set_gamepad_vibration(int gamepad, float leftMotor,
                                      float rightMotor, float duration) {
  panic("unimplemented");
};
bool X11Window::is_mouse_button_pressed(MouseButton button) {
  panic("unimplemented");
};
bool X11Window::is_mouse_button_down(MouseButton button) {
  panic("unimplemented");
};
bool X11Window::is_mouse_button_released(MouseButton button) {
  panic("unimplemented");
};
Vec2 X11Window::get_mouse_position() { panic("unimplemented"); };
Vec2 X11Window::get_mouse_delta() { panic("unimplemented"); };
Vec2 X11Window::get_mouse_wheel_move() { panic("unimplemented"); };
void X11Window::set_mouse_cursor(int cursor) { panic("unimplemented"); };
Vec2 X11Window::get_touch_position(int index) { panic("unimplemented"); };
int X11Window::get_touch_point_id(int index) { panic("unimplemented"); };
int X11Window::get_touch_point_count() { panic("unimplemented"); };
void X11Window::take_screenshot(std::string fileName) {
  panic("unimplemented");
};
void X11Window::open_url(std::string url) { panic("unimplemented"); };
#endif