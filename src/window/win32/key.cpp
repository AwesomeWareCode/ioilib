#ifdef __WIN32__
#include "window.hpp"
#include <windows.h>

bool Win32Window::is_key_pressed(KeyboardKey key) {

  //   panic("unimplemented on win32: is_key_pressed");
  return false;
}
bool Win32Window::is_key_down(KeyboardKey key) {
  //   panic("unimplemented on win32: is_key_down");
  return false;
}
bool Win32Window::is_key_released(KeyboardKey key) {
  //   panic("unimplemented on win32: is_key_released");
  return false;
}
std::string Win32Window::get_key_name(KeyboardKey key) {
  //   panic("unimplemented on win32: get_key_name");
  return "";
}
#endif