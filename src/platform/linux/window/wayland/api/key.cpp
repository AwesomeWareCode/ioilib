#ifdef __linux__
#include "../window.hpp"
#include "ioilib/utils/print.hpp"

bool WaylandWindow::is_key_pressed(KeyboardKey key) {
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
bool WaylandWindow::is_key_down(KeyboardKey key) {
  int native_key = key_to_native_key(key);
  for (auto key : mKeyStateMap) {
    if (key.first == native_key) {
      if (key.second == 0b010) {
        return true;
      }
    }
  }
  return false;
}
bool WaylandWindow::is_key_released(KeyboardKey key) {
  int native_key = key_to_native_key(key);
  for (auto key : mKeyStateMap) {
    if (key.first == native_key) {
      if (key.second == 0b100) {
        return true;
      }
    }
  }
  return false;
}
std::string WaylandWindow::get_key_name(KeyboardKey key) {
  panic("get_key_name unimplemented on wayland");
}

#endif