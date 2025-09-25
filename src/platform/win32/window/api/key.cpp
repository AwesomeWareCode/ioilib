#include "../window.hpp"
#include "ioilib/utils/print.hpp"

bool Win32Window::is_key_pressed(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : mKeyStateMap) {
        if (key.first == native_key) {
            if ((key.second & BITWISE_BUTTON_PRESSED) == BITWISE_BUTTON_PRESSED) {
                return true;
            }
        }
    }

    return false;
}
bool Win32Window::is_key_down(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : mKeyStateMap) {
        if (key.first == native_key) {
            if ((key.second & BITWISE_BUTTON_DOWN) == BITWISE_BUTTON_DOWN) {
                return true;
            }
        }
    }
    return false;
}
bool Win32Window::is_key_released(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : mKeyStateMap) {
        if (key.first == native_key) {
            if (key.second == BITWISE_BUTTON_RELEASED) {
                mKeyStateMap[key.first] = BITWISE_BUTTON_READY_REMOVE;
                return true;
            }
        }
    }
    return false;
}
std::string Win32Window::get_key_name(KeyboardKey key) {
    panic("get_key_name unimplemented on wayland");
}
