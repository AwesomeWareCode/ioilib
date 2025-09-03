#ifdef __linux__
#include "../../../../shared/window.hpp"
#include "../window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdio>
#include <xcb/xcb_keysyms.h>
#include <xkbcommon/xkbcommon-keysyms.h>

bool X11Window::is_key_pressed(KeyboardKey key) {
  int native_key = key_to_native_key(key);
  for (auto key : mKeyStateMap) {
    if (key.first == native_key) {
      if (key.second == 0b011) {
        return true;
      }
    }
  }

  return false;
}
bool X11Window::is_key_down(KeyboardKey key) {
  int native_key = key_to_native_key(key);
  for (auto key : mKeyStateMap) {
    if (key.first == native_key) {
      if (key.second == 0b010) {
        return true;
      }
    }
  }
  return false;
};
bool X11Window::is_key_released(KeyboardKey key) {
  int native_key = key_to_native_key(key);
  for (auto key : mKeyStateMap) {
    if (key.first == native_key) {
      if (key.second == 0b100) {
        return true;
      }
    }
  }
  return false;
};
std::string X11Window::get_key_name(KeyboardKey key) {
  panic("unimplemented");
};
#endif