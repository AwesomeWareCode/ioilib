#include "ioilib/utils/print.hpp"
#include "window.hpp"

bool Win32Window::is_fullscreen() {
  panic("unimplemented on win32: is_fullscreen");
}
bool Win32Window::is_hidden() { panic("unimplemented on win32: is_hidden"); }
bool Win32Window::is_minimized() {
  panic("unimplemented on win32: is_minimized");
}
bool Win32Window::is_maximized() {
  panic("unimplemented on win32: is_maximized");
}
bool Win32Window::is_focused() { panic("unimplemented on win32: is_focused"); }
void Win32Window::toggle_fullscreen() {
  panic("unimplemented on win32: toggle_fullscreen");
}
void Win32Window::toggle_borderless_windowed() {
  panic("unimplemented on win32: toggle_borderless_windowed");
}
void Win32Window::maximize() { panic("unimplemented on win32: maximize"); }
void Win32Window::minimize() { panic("unimplemented on win32: minimize"); }
void Win32Window::restore() { panic("unimplemented on win32: restore"); }
void Win32Window::set_window_icon(Image image) {
  panic("unimplemented on win32: set_window_icon");
}
void Win32Window::set_window_title(std::string title) {
  panic("unimplemented on win32: set_window_title");
}
void Win32Window::set_window_min_size(int width, int height) {
  panic("unimplemented on win32: set_window_min_size");
}
void Win32Window::set_window_max_size(int width, int height) {
  panic("unimplemented on win32: set_window_max_size");
}
void Win32Window::set_window_size(int width, int height) {
  panic("unimplemented on win32: set_window_size");
}
void Win32Window::set_window_opacity(float opacity) {
  panic("unimplemented on win32: set_window_opacity");
}
Vec2 Win32Window::get_window_position() {
  panic("unimplemented on win32: get_window_position");
}
void Win32Window::set_window_position(Vec2 pos) {
  panic("unimplemented on win32: set_window_position");
}
std::vector<uint8_t> Win32Window::get_clipboard_contents() {
  panic("unimplemented on win32: get_clipboard_contents");
}
void Win32Window::take_screenshot(std::string fileName) {
  panic("unimplemented on win32: take_screenshot");
}
void Win32Window::open_url(std::string url) {
  panic("unimplemented on win32: open_url");
}
