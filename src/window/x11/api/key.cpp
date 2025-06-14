#include "../keysymdef.h"
#include "../window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdio>
#include <xcb/xcb_keysyms.h>

int key_to_xkey(KeyboardKey key) {
  switch (key) {
  case KeyboardKey::Null:
    return XK_VoidSymbol;
  case KeyboardKey::APOSTROPHE:
    return XK_apostrophe;
  case KeyboardKey::COMMA:
    return XK_comma;
  case KeyboardKey::MINUS:
    return XK_minus;
  case KeyboardKey::PERIOD:
    return XK_period;
  case KeyboardKey::SLASH:
    return XK_slash;
  case KeyboardKey::ZERO:
    return XK_0;
  case KeyboardKey::ONE:
    return XK_1;
  case KeyboardKey::TWO:
    return XK_2;
  case KeyboardKey::THREE:
    return XK_3;
  case KeyboardKey::FOUR:
    return XK_4;
  case KeyboardKey::FIVE:
    return XK_5;
  case KeyboardKey::SIX:
    return XK_6;
  case KeyboardKey::SEVEN:
    return XK_7;
  case KeyboardKey::EIGHT:
    return XK_8;
  case KeyboardKey::NINE:
    return XK_9;
  case KeyboardKey::SEMICOLON:
    return XK_semicolon;
  case KeyboardKey::EQUAL:
    return XK_equal;
  case KeyboardKey::A:
    return XK_A;
  case KeyboardKey::B:
    return XK_B;
  case KeyboardKey::C:
    return XK_C;
  case KeyboardKey::D:
    return XK_D;
  case KeyboardKey::E:
    return XK_E;
  case KeyboardKey::F:
    return XK_F;
  case KeyboardKey::G:
    return XK_G;
  case KeyboardKey::H:
    return XK_H;
  case KeyboardKey::I:
    return XK_I;
  case KeyboardKey::J:
    return XK_J;
  case KeyboardKey::K:
    return XK_K;
  case KeyboardKey::L:
    return XK_L;
  case KeyboardKey::M:
    return XK_M;
  case KeyboardKey::N:
    return XK_N;
  case KeyboardKey::O:
    return XK_O;
  case KeyboardKey::P:
    return XK_P;
  case KeyboardKey::Q:
    return XK_Q;
  case KeyboardKey::R:
    return XK_R;
  case KeyboardKey::S:
    return XK_S;
  case KeyboardKey::T:
    return XK_T;
  case KeyboardKey::U:
    return XK_U;
  case KeyboardKey::V:
    return XK_V;
  case KeyboardKey::W:
    return XK_W;
  case KeyboardKey::X:
    return XK_X;
  case KeyboardKey::Y:
    return XK_Y;
  case KeyboardKey::Z:
    return XK_Z;
  case KeyboardKey::LEFT_BRACKET:
    return XK_bracketleft;
  case KeyboardKey::BACKSLASH:
    return XK_backslash;
  case KeyboardKey::RIGHT_BRACKET:
    return XK_bracketright;
  case KeyboardKey::GRAVE:
    return XK_grave;
  case KeyboardKey::SPACE:
    return XK_space;
  case KeyboardKey::ESCAPE:
    return XK_Escape;
  case KeyboardKey::ENTER:
    return XK_Return;
  case KeyboardKey::TAB:
    return XK_Tab;
  case KeyboardKey::BACKSPACE:
    return XK_BackSpace;
  case KeyboardKey::INSERT:
    return XK_Insert;
  case KeyboardKey::DELETE:
    return XK_Delete;
  case KeyboardKey::RIGHT:
    return XK_Right;
  case KeyboardKey::LEFT:
    return XK_Left;
  case KeyboardKey::DOWN:
    return XK_Down;
  case KeyboardKey::UP:
    return XK_Up;
  case KeyboardKey::PAGE_UP:
    return XK_Page_Up;
  case KeyboardKey::PAGE_DOWN:
    return XK_Page_Down;
  case KeyboardKey::HOME:
    return XK_Home;
  case KeyboardKey::END:
    return XK_End;
  case KeyboardKey::CAPS_LOCK:
    return XK_Caps_Lock;
  case KeyboardKey::SCROLL_LOCK:
    return XK_Scroll_Lock;
  case KeyboardKey::NUM_LOCK:
    return XK_Num_Lock;
  case KeyboardKey::PRINT_SCREEN:
    return XK_3270_PrintScreen;
  case KeyboardKey::PAUSE:
    return XK_Pause;
  case KeyboardKey::F1:
    return XK_F1;
  case KeyboardKey::F2:
    return XK_F2;
  case KeyboardKey::F3:
    return XK_F3;
  case KeyboardKey::F4:
    return XK_F4;
  case KeyboardKey::F5:
    return XK_F5;
  case KeyboardKey::F6:
    return XK_F6;
  case KeyboardKey::F7:
    return XK_F7;
  case KeyboardKey::F8:
    return XK_F8;
  case KeyboardKey::F9:
    return XK_F9;
  case KeyboardKey::F10:
    return XK_F10;
  case KeyboardKey::F11:
    return XK_F11;
  case KeyboardKey::F12:
    return XK_F12;
  case KeyboardKey::LEFT_SHIFT:
    return XK_Shift_L;
  case KeyboardKey::LEFT_CONTROL:
    return XK_Control_L;
  case KeyboardKey::LEFT_ALT:
    return XK_Alt_L;
  case KeyboardKey::LEFT_SUPER:
    return XK_Super_L;
  case KeyboardKey::RIGHT_SHIFT:
    return XK_Shift_R;
  case KeyboardKey::RIGHT_CONTROL:
    return XK_Control_R;
  case KeyboardKey::RIGHT_ALT:
    return XK_Alt_R;
  case KeyboardKey::RIGHT_SUPER:
    return XK_Super_R;
  case KeyboardKey::KB_MENU:
    return XK_Menu;
  case KeyboardKey::KP_0:
    return XK_KP_0;
  case KeyboardKey::KP_1:
    return XK_KP_1;
  case KeyboardKey::KP_2:
    return XK_KP_2;
  case KeyboardKey::KP_3:
    return XK_KP_3;
  case KeyboardKey::KP_4:
    return XK_KP_4;
  case KeyboardKey::KP_5:
    return XK_KP_5;
  case KeyboardKey::KP_6:
    return XK_KP_6;
  case KeyboardKey::KP_7:
    return XK_KP_7;
  case KeyboardKey::KP_8:
    return XK_KP_8;
  case KeyboardKey::KP_9:
    return XK_KP_9;
  case KeyboardKey::KP_DECIMAL:
    return XK_KP_Decimal;
  case KeyboardKey::KP_DIVIDE:
    return XK_KP_Divide;
  case KeyboardKey::KP_MULTIPLY:
    return XK_KP_Multiply;
  case KeyboardKey::KP_SUBTRACT:
    return XK_KP_Subtract;
  case KeyboardKey::KP_ADD:
    return XK_KP_Add;
  case KeyboardKey::KP_ENTER:
    return XK_KP_Enter;
  case KeyboardKey::KP_EQUAL:
    return XK_KP_Equal;
  default:
    return XK_VoidSymbol;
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