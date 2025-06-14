#include "../window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdio>
#include <xcb/xcb_keysyms.h>
#include <xkbcommon/xkbcommon-keysyms.h>

int key_to_xkey(KeyboardKey key) {
  switch (key) {
  case KeyboardKey::Null:
    return XKB_KEY_VoidSymbol;
  case KeyboardKey::APOSTROPHE:
    return XKB_KEY_apostrophe;
  case KeyboardKey::COMMA:
    return XKB_KEY_comma;
  case KeyboardKey::MINUS:
    return XKB_KEY_minus;
  case KeyboardKey::PERIOD:
    return XKB_KEY_period;
  case KeyboardKey::SLASH:
    return XKB_KEY_slash;
  case KeyboardKey::ZERO:
    return XKB_KEY_0;
  case KeyboardKey::ONE:
    return XKB_KEY_1;
  case KeyboardKey::TWO:
    return XKB_KEY_2;
  case KeyboardKey::THREE:
    return XKB_KEY_3;
  case KeyboardKey::FOUR:
    return XKB_KEY_4;
  case KeyboardKey::FIVE:
    return XKB_KEY_5;
  case KeyboardKey::SIX:
    return XKB_KEY_6;
  case KeyboardKey::SEVEN:
    return XKB_KEY_7;
  case KeyboardKey::EIGHT:
    return XKB_KEY_8;
  case KeyboardKey::NINE:
    return XKB_KEY_9;
  case KeyboardKey::SEMICOLON:
    return XKB_KEY_semicolon;
  case KeyboardKey::EQUAL:
    return XKB_KEY_equal;
  case KeyboardKey::A:
    return XKB_KEY_A;
  case KeyboardKey::B:
    return XKB_KEY_B;
  case KeyboardKey::C:
    return XKB_KEY_C;
  case KeyboardKey::D:
    return XKB_KEY_D;
  case KeyboardKey::E:
    return XKB_KEY_E;
  case KeyboardKey::F:
    return XKB_KEY_F;
  case KeyboardKey::G:
    return XKB_KEY_G;
  case KeyboardKey::H:
    return XKB_KEY_H;
  case KeyboardKey::I:
    return XKB_KEY_I;
  case KeyboardKey::J:
    return XKB_KEY_J;
  case KeyboardKey::K:
    return XKB_KEY_K;
  case KeyboardKey::L:
    return XKB_KEY_L;
  case KeyboardKey::M:
    return XKB_KEY_M;
  case KeyboardKey::N:
    return XKB_KEY_N;
  case KeyboardKey::O:
    return XKB_KEY_O;
  case KeyboardKey::P:
    return XKB_KEY_P;
  case KeyboardKey::Q:
    return XKB_KEY_Q;
  case KeyboardKey::R:
    return XKB_KEY_R;
  case KeyboardKey::S:
    return XKB_KEY_S;
  case KeyboardKey::T:
    return XKB_KEY_T;
  case KeyboardKey::U:
    return XKB_KEY_U;
  case KeyboardKey::V:
    return XKB_KEY_V;
  case KeyboardKey::W:
    return XKB_KEY_W;
  case KeyboardKey::X:
    return XKB_KEY_X;
  case KeyboardKey::Y:
    return XKB_KEY_Y;
  case KeyboardKey::Z:
    return XKB_KEY_Z;
  case KeyboardKey::LEFT_BRACKET:
    return XKB_KEY_bracketleft;
  case KeyboardKey::BACKSLASH:
    return XKB_KEY_backslash;
  case KeyboardKey::RIGHT_BRACKET:
    return XKB_KEY_bracketright;
  case KeyboardKey::GRAVE:
    return XKB_KEY_grave;
  case KeyboardKey::SPACE:
    return XKB_KEY_space;
  case KeyboardKey::ESCAPE:
    return XKB_KEY_Escape;
  case KeyboardKey::ENTER:
    return XKB_KEY_Return;
  case KeyboardKey::TAB:
    return XKB_KEY_Tab;
  case KeyboardKey::BACKSPACE:
    return XKB_KEY_BackSpace;
  case KeyboardKey::INSERT:
    return XKB_KEY_Insert;
  case KeyboardKey::DELETE:
    return XKB_KEY_Delete;
  case KeyboardKey::RIGHT:
    return XKB_KEY_Right;
  case KeyboardKey::LEFT:
    return XKB_KEY_Left;
  case KeyboardKey::DOWN:
    return XKB_KEY_Down;
  case KeyboardKey::UP:
    return XKB_KEY_Up;
  case KeyboardKey::PAGE_UP:
    return XKB_KEY_Page_Up;
  case KeyboardKey::PAGE_DOWN:
    return XKB_KEY_Page_Down;
  case KeyboardKey::HOME:
    return XKB_KEY_Home;
  case KeyboardKey::END:
    return XKB_KEY_End;
  case KeyboardKey::CAPS_LOCK:
    return XKB_KEY_Caps_Lock;
  case KeyboardKey::SCROLL_LOCK:
    return XKB_KEY_Scroll_Lock;
  case KeyboardKey::NUM_LOCK:
    return XKB_KEY_Num_Lock;
  case KeyboardKey::PRINT_SCREEN:
    return XKB_KEY_3270_PrintScreen;
  case KeyboardKey::PAUSE:
    return XKB_KEY_Pause;
  case KeyboardKey::F1:
    return XKB_KEY_F1;
  case KeyboardKey::F2:
    return XKB_KEY_F2;
  case KeyboardKey::F3:
    return XKB_KEY_F3;
  case KeyboardKey::F4:
    return XKB_KEY_F4;
  case KeyboardKey::F5:
    return XKB_KEY_F5;
  case KeyboardKey::F6:
    return XKB_KEY_F6;
  case KeyboardKey::F7:
    return XKB_KEY_F7;
  case KeyboardKey::F8:
    return XKB_KEY_F8;
  case KeyboardKey::F9:
    return XKB_KEY_F9;
  case KeyboardKey::F10:
    return XKB_KEY_F10;
  case KeyboardKey::F11:
    return XKB_KEY_F11;
  case KeyboardKey::F12:
    return XKB_KEY_F12;
  case KeyboardKey::LEFT_SHIFT:
    return XKB_KEY_Shift_L;
  case KeyboardKey::LEFT_CONTROL:
    return XKB_KEY_Control_L;
  case KeyboardKey::LEFT_ALT:
    return XKB_KEY_Alt_L;
  case KeyboardKey::LEFT_SUPER:
    return XKB_KEY_Super_L;
  case KeyboardKey::RIGHT_SHIFT:
    return XKB_KEY_Shift_R;
  case KeyboardKey::RIGHT_CONTROL:
    return XKB_KEY_Control_R;
  case KeyboardKey::RIGHT_ALT:
    return XKB_KEY_Alt_R;
  case KeyboardKey::RIGHT_SUPER:
    return XKB_KEY_Super_R;
  case KeyboardKey::KB_MENU:
    return XKB_KEY_Menu;
  case KeyboardKey::KP_0:
    return XKB_KEY_KP_0;
  case KeyboardKey::KP_1:
    return XKB_KEY_KP_1;
  case KeyboardKey::KP_2:
    return XKB_KEY_KP_2;
  case KeyboardKey::KP_3:
    return XKB_KEY_KP_3;
  case KeyboardKey::KP_4:
    return XKB_KEY_KP_4;
  case KeyboardKey::KP_5:
    return XKB_KEY_KP_5;
  case KeyboardKey::KP_6:
    return XKB_KEY_KP_6;
  case KeyboardKey::KP_7:
    return XKB_KEY_KP_7;
  case KeyboardKey::KP_8:
    return XKB_KEY_KP_8;
  case KeyboardKey::KP_9:
    return XKB_KEY_KP_9;
  case KeyboardKey::KP_DECIMAL:
    return XKB_KEY_KP_Decimal;
  case KeyboardKey::KP_DIVIDE:
    return XKB_KEY_KP_Divide;
  case KeyboardKey::KP_MULTIPLY:
    return XKB_KEY_KP_Multiply;
  case KeyboardKey::KP_SUBTRACT:
    return XKB_KEY_KP_Subtract;
  case KeyboardKey::KP_ADD:
    return XKB_KEY_KP_Add;
  case KeyboardKey::KP_ENTER:
    return XKB_KEY_KP_Enter;
  case KeyboardKey::KP_EQUAL:
    return XKB_KEY_KP_Equal;
  default:
    return XKB_KEY_VoidSymbol;
  }
}

bool X11Window::is_key_pressed(KeyboardKey key) {
  int xkey = key_to_xkey(key);
  for (auto key : mKeyStateMap) {
    if (key.first == xkey) {
      if (key.second == 0b011) {
        return true;
      }
    }
  }

  return false;
}
bool X11Window::is_key_pressed_repeat(KeyboardKey key) {
  panic("unimplemented");
};
bool X11Window::is_key_down(KeyboardKey key) {
  int xkey = key_to_xkey(key);
  for (auto key : mKeyStateMap) {
    if (key.first == xkey) {
      if (key.second == 0b010) {
        return true;
      }
    }
  }
  return false;
};
bool X11Window::is_key_released(KeyboardKey key) {
  int xkey = key_to_xkey(key);
  for (auto key : mKeyStateMap) {
    if (key.first == xkey) {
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