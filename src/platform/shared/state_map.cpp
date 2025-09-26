#include "window.hpp"

bool DesktopPlatform::is_key_pressed(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : keyStateMap) {
        if (key.first == native_key) {
            if ((key.second & BITWISE_BUTTON_PRESSED) == BITWISE_BUTTON_PRESSED) {
                return true;
            }
        }
    }

    return false;
}
bool DesktopPlatform::is_key_down(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : keyStateMap) {
        if (key.first == native_key) {
            if ((key.second & BITWISE_BUTTON_DOWN) == BITWISE_BUTTON_DOWN) {
                return true;
            }
        }
    }
    return false;
}
bool DesktopPlatform::is_key_released(KeyboardKey key) {
    int native_key = key_to_native_key(key);
    for (auto key : keyStateMap) {
        if (key.first == native_key) {
            if (key.second == BITWISE_BUTTON_RELEASED) {
                keyStateMap[key.first] = BITWISE_BUTTON_READY_REMOVE;
                return true;
            }
        }
    }
    return false;
}

#define CHECK_STATUS(en, bitwise) (mouseButtonMap[(int)en] & bitwise) == bitwise 

bool DesktopPlatform::is_mouse_button_pressed(MouseButton button) {
    return CHECK_STATUS(button, BITWISE_BUTTON_PRESSED);
}
bool DesktopPlatform::is_mouse_button_down(MouseButton button) {
    return CHECK_STATUS(button, BITWISE_BUTTON_DOWN);
}
bool DesktopPlatform::is_mouse_button_released(MouseButton button) {
    return CHECK_STATUS(button, BITWISE_BUTTON_RELEASED);
}


void DesktopPlatform::reset_state_map() {
    std::vector<unsigned int> toRemove;
    for (auto key : keyStateMap) {
        if (key.second == BITWISE_BUTTON_READY_REMOVE) {
            toRemove.push_back(key.first);
        }
    }

    for (auto key : toRemove) {
        auto it = keyStateMap.find(key);
        keyStateMap.erase(it, std::next(it));
    }

    // for each button in the mouse map, reset the bitmask, but preserve
    // BITWISE_BUTTON_DOWN if it's set.
    for (auto mouse : mouseButtonMap) {
        uint8_t bitMask = 0;
        if ((mouseButtonMap[mouse] & BITWISE_BUTTON_DOWN) == BITWISE_BUTTON_DOWN) {
            bitMask |= BITWISE_BUTTON_DOWN;
        }
        mouseButtonMap[mouse] = bitMask;
    }
}