#include "window.hpp"
#include "ioilib/utils/print.hpp"

bool Win32Window::is_mouse_button_pressed(MouseButton button) {
  panic("unimplemented on win32: is_mouse_button_pressed");
}
bool Win32Window::is_mouse_button_down(MouseButton button) {
  panic("unimplemented on win32: is_mouse_button_down");
}
bool Win32Window::is_mouse_button_released(MouseButton button) {
  panic("unimplemented on win32: is_mouse_button_released");
}
Vec2 Win32Window::get_mouse_position() {
  return mMousePos;
  // panic("unimplemented on win32: get_mouse_position");
}
Vec2 Win32Window::get_mouse_delta() {
  panic("unimplemented on win32: get_mouse_delta");
}
Vec2 Win32Window::get_mouse_wheel_move() {
  panic("unimplemented on win32: get_mouse_wheel_move");
}
void Win32Window::set_mouse_cursor(MouseCursor cursor) {
  // panic("unimplemented on win32: set_mouse_cursor");
}
