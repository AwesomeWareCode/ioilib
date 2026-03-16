#include "../shared/window.hpp"

int key_to_native_key(KeyboardKey key) {
  switch (key) {
    //   case KeyboardKey::Null:
    //     return '0';
    //   case KeyboardKey::APOSTROPHE:
    //     return VK_OEM_7;
    //   case KeyboardKey::COMMA:
    //     return VK_OEM_COMMA;
    //   case KeyboardKey::MINUS:
    //     return VK_OEM_MINUS;
    //   case KeyboardKey::PERIOD:
    //     return VK_OEM_PERIOD;
    //   case KeyboardKey::SLASH:
    //     return VK_OEM_2;
    //   case KeyboardKey::ZERO:
    //     return '0';
    //   case KeyboardKey::ONE:
    //     return '1';
    //   case KeyboardKey::TWO:
    //     return '2';
    //   case KeyboardKey::THREE:
    //     return '3';
    //   case KeyboardKey::FOUR:
    //     return '4';
    //   case KeyboardKey::FIVE:
    //     return '5';
    //   case KeyboardKey::SIX:
    //     return '6';
    //   case KeyboardKey::SEVEN:
    //     return '7';
    //   case KeyboardKey::EIGHT:
    //     return '8';
    //   case KeyboardKey::NINE:
    //     return '9';
    //   case KeyboardKey::SEMICOLON:
    //     return VK_OEM_1;
    //   case KeyboardKey::EQUAL:
    //     return VK_OEM_PLUS;
    //   case KeyboardKey::A:
    //     return 'A';
    //   case KeyboardKey::B:
    //     return 'B';
    //   case KeyboardKey::C:
    //     return 'C';
    //   case KeyboardKey::D:
    //     return 'D';
    //   case KeyboardKey::E:
    //     return 'E';
    //   case KeyboardKey::F:
    //     return 'F';
    //   case KeyboardKey::G:
    //     return 'G';
    //   case KeyboardKey::H:
    //     return 'H';
    //   case KeyboardKey::I:
    //     return 'I';
    //   case KeyboardKey::J:
    //     return 'J';
    //   case KeyboardKey::K:
    //     return 'K';
    //   case KeyboardKey::L:
    //     return 'L';
    //   case KeyboardKey::M:
    //     return 'M';
    //   case KeyboardKey::N:
    //     return 'N';
    //   case KeyboardKey::O:
    //     return 'O';
    //   case KeyboardKey::P:
    //     return 'P';
    //   case KeyboardKey::Q:
    //     return 'Q';
    //   case KeyboardKey::R:
    //     return 'R';
    //   case KeyboardKey::S:
    //     return 'S';
    //   case KeyboardKey::T:
    //     return 'T';
    //   case KeyboardKey::U:
    //     return 'U';
    //   case KeyboardKey::V:
    //     return 'V';
    //   case KeyboardKey::W:
    //     return 'W';
    //   case KeyboardKey::X:
    //     return 'X';
    //   case KeyboardKey::Y:
    //     return 'Y';
    //   case KeyboardKey::Z:
    //     return 'Z';
    //   case KeyboardKey::LEFT_BRACKET:
    //     return VK_OEM_4;
    //   case KeyboardKey::BACKSLASH:
    //     return VK_OEM_102;
    //   case KeyboardKey::RIGHT_BRACKET:
    //     return VK_OEM_6;
    //   case KeyboardKey::GRAVE:
    //     return VK_OEM_3;
    //   case KeyboardKey::SPACE:
    //     return VK_SPACE;
    //   case KeyboardKey::ESCAPE:
    //     return VK_ESCAPE;
    //   case KeyboardKey::ENTER:
    //     return VK_RETURN;
    //   case KeyboardKey::TAB:
    //     return VK_TAB;
    //   case KeyboardKey::BACKSPACE:
    //     return VK_BACK;
    //   case KeyboardKey::INSERT:
    //     return VK_INSERT;
    //   case KeyboardKey::Delete:
    //     return VK_DELETE;
    //   case KeyboardKey::RIGHT:
    //     return VK_RIGHT;
    //   case KeyboardKey::LEFT:
    //     return VK_LEFT;
    //   case KeyboardKey::DOWN:
    //     return VK_DOWN;
    //   case KeyboardKey::UP:
    //     return VK_UP;
    //   case KeyboardKey::PAGE_UP:
    //     return VK_PRIOR;
    //   case KeyboardKey::PAGE_DOWN:
    //     return VK_NEXT;
    //   case KeyboardKey::HOME:
    //     return VK_HOME;
    //   case KeyboardKey::END:
    //     return VK_END;
    //   case KeyboardKey::CAPS_LOCK:
    //     return VK_CAPITAL;
    //   case KeyboardKey::SCROLL_LOCK:
    //     return VK_SCROLL;
    //   case KeyboardKey::NUM_LOCK:
    //     return VK_NUMLOCK;
    //   case KeyboardKey::PRINT_SCREEN:
    //     return VK_SNAPSHOT;
    //   case KeyboardKey::PAUSE:
    //     return VK_PAUSE;
    //   case KeyboardKey::F1:
    //     return VK_F1;
    //   case KeyboardKey::F2:
    //     return VK_F2;
    //   case KeyboardKey::F3:
    //     return VK_F3;
    //   case KeyboardKey::F4:
    //     return VK_F4;
    //   case KeyboardKey::F5:
    //     return VK_F5;
    //   case KeyboardKey::F6:
    //     return VK_F6;
    //   case KeyboardKey::F7:
    //     return VK_F7;
    //   case KeyboardKey::F8:
    //     return VK_F8;
    //   case KeyboardKey::F9:
    //     return VK_F9;
    //   case KeyboardKey::F10:
    //     return VK_F10;
    //   case KeyboardKey::F11:
    //     return VK_F11;
    //   case KeyboardKey::F12:
    //     return VK_F12;
    //   case KeyboardKey::LEFT_SHIFT:
    //     return VK_LSHIFT;
    //   case KeyboardKey::LEFT_CONTROL:
    //     return VK_LCONTROL;
    //   case KeyboardKey::LEFT_ALT:
    //     return VK_LMENU;
    //   case KeyboardKey::LEFT_SUPER:
    //     return VK_LWIN;
    //   case KeyboardKey::RIGHT_SHIFT:
    //     return VK_RSHIFT;
    //   case KeyboardKey::RIGHT_CONTROL:
    //     return VK_RCONTROL;
    //   case KeyboardKey::RIGHT_ALT:
    //     return VK_RMENU;
    //   case KeyboardKey::RIGHT_SUPER:
    //     return VK_RWIN;
    //   case KeyboardKey::KP_0:
    //     return VK_NUMPAD0;
    //   case KeyboardKey::KP_1:
    //     return VK_NUMPAD1;
    //   case KeyboardKey::KP_2:
    //     return VK_NUMPAD2;
    //   case KeyboardKey::KP_3:
    //     return VK_NUMPAD3;
    //   case KeyboardKey::KP_4:
    //     return VK_NUMPAD4;
    //   case KeyboardKey::KP_5:
    //     return VK_NUMPAD5;
    //   case KeyboardKey::KP_6:
    //     return VK_NUMPAD6;
    //   case KeyboardKey::KP_7:
    //     return VK_NUMPAD7;
    //   case KeyboardKey::KP_8:
    //     return VK_NUMPAD8;
    //   case KeyboardKey::KP_9:
    //     return VK_NUMPAD9;
    //   case KeyboardKey::KP_DECIMAL:
    //     return VK_DECIMAL;
    //   case KeyboardKey::KP_DIVIDE:
    //     return VK_DIVIDE;
    //   case KeyboardKey::KP_MULTIPLY:
    //     return VK_MULTIPLY;
    //   case KeyboardKey::KP_SUBTRACT:
    //     return VK_SUBTRACT;
    //   case KeyboardKey::KP_ADD:
    //     return VK_ADD;
    //   case KeyboardKey::KP_ENTER:
    //     return VK_RETURN;
    //   case KeyboardKey::KP_EQUAL:
    //     return VK_OEM_PLUS;
  default:
    return '0';
  }
}

KeyboardKey native_key_to_key(int key) {
  switch (key) {
  // case VK_OEM_7: return KeyboardKey::APOSTROPHE;
  // case VK_OEM_COMMA: return KeyboardKey::COMMA;
  // case VK_OEM_MINUS: return KeyboardKey::MINUS;
  // case VK_OEM_PERIOD: return KeyboardKey::PERIOD;
  // case VK_OEM_2: return KeyboardKey::SLASH;
  // case '0': return KeyboardKey::ZERO;
  // case '1': return KeyboardKey::ONE;
  // case '2': return KeyboardKey::TWO;
  // case '3': return KeyboardKey::THREE;
  // case '4': return KeyboardKey::FOUR;
  // case '5': return KeyboardKey::FIVE;
  // case '6': return KeyboardKey::SIX;
  // case '7': return KeyboardKey::SEVEN;
  // case '8': return KeyboardKey::EIGHT;
  // case '9': return KeyboardKey::NINE;
  // case VK_OEM_1: return KeyboardKey::SEMICOLON;
  // case VK_OEM_PLUS: return KeyboardKey::EQUAL;
  // case 'A': return KeyboardKey::A;
  // case 'B': return KeyboardKey::B;
  // case 'C': return KeyboardKey::C;
  // case 'D': return KeyboardKey::D;
  // case 'E': return KeyboardKey::E;
  // case 'F': return KeyboardKey::F;
  // case 'G': return KeyboardKey::G;
  // case 'H': return KeyboardKey::H;
  // case 'I': return KeyboardKey::I;
  // case 'J': return KeyboardKey::J;
  // case 'K': return KeyboardKey::K;
  // case 'L': return KeyboardKey::L;
  // case 'M': return KeyboardKey::M;
  // case 'N': return KeyboardKey::N;
  // case 'O': return KeyboardKey::O;
  // case 'P': return KeyboardKey::P;
  // case 'Q': return KeyboardKey::Q;
  // case 'R': return KeyboardKey::R;
  // case 'S': return KeyboardKey::S;
  // case 'T': return KeyboardKey::T;
  // case 'U': return KeyboardKey::U;
  // case 'V': return KeyboardKey::V;
  // case 'W': return KeyboardKey::W;
  // case 'X': return KeyboardKey::X;
  // case 'Y': return KeyboardKey::Y;
  // case 'Z': return KeyboardKey::Z;
  // case VK_OEM_4: return KeyboardKey::LEFT_BRACKET;
  // case VK_OEM_102: return KeyboardKey::BACKSLASH;
  // case VK_OEM_6: return KeyboardKey::RIGHT_BRACKET;
  // case VK_OEM_3: return KeyboardKey::GRAVE;
  // case VK_SPACE: return KeyboardKey::SPACE;
  // case VK_ESCAPE: return KeyboardKey::ESCAPE;
  // case VK_RETURN: return KeyboardKey::ENTER;
  // case VK_TAB: return KeyboardKey::TAB;
  // case VK_BACK: return KeyboardKey::BACKSPACE;
  // case VK_INSERT: return KeyboardKey::INSERT;
  // case VK_DELETE: return KeyboardKey::Delete;
  // case VK_RIGHT: return KeyboardKey::RIGHT;
  // case VK_LEFT: return KeyboardKey::LEFT;
  // case VK_DOWN: return KeyboardKey::DOWN;
  // case VK_UP: return KeyboardKey::UP;
  // case VK_PRIOR: return KeyboardKey::PAGE_UP;
  // case VK_NEXT: return KeyboardKey::PAGE_DOWN;
  // case VK_HOME: return KeyboardKey::HOME;
  // case VK_END: return KeyboardKey::END;
  // case VK_CAPITAL: return KeyboardKey::CAPS_LOCK;
  // case VK_SCROLL: return KeyboardKey::SCROLL_LOCK;
  // case VK_NUMLOCK: return KeyboardKey::NUM_LOCK;
  // case VK_SNAPSHOT: return KeyboardKey::PRINT_SCREEN;
  // case VK_PAUSE: return KeyboardKey::PAUSE;
  // case VK_F1: return KeyboardKey::F1;
  // case VK_F2: return KeyboardKey::F2;
  // case VK_F3: return KeyboardKey::F3;
  // case VK_F4: return KeyboardKey::F4;
  // case VK_F5: return KeyboardKey::F5;
  // case VK_F6: return KeyboardKey::F6;
  // case VK_F7: return KeyboardKey::F7;
  // case VK_F8: return KeyboardKey::F8;
  // case VK_F9: return KeyboardKey::F9;
  // case VK_F10: return KeyboardKey::F10;
  // case VK_F11: return KeyboardKey::F11;
  // case VK_F12: return KeyboardKey::F12;
  // case VK_LSHIFT: return KeyboardKey::LEFT_SHIFT;
  // case VK_LCONTROL: return KeyboardKey::LEFT_CONTROL;
  // case VK_LMENU: return KeyboardKey::LEFT_ALT;
  // case VK_LWIN: return KeyboardKey::LEFT_SUPER;
  // case VK_RSHIFT: return KeyboardKey::RIGHT_SHIFT;
  // case VK_RCONTROL: return KeyboardKey::RIGHT_CONTROL;
  // case VK_RMENU: return KeyboardKey::RIGHT_ALT;
  // case VK_RWIN: return KeyboardKey::RIGHT_SUPER;
  // case VK_NUMPAD0: return KeyboardKey::KP_0;
  // case VK_NUMPAD1: return KeyboardKey::KP_1;
  // case VK_NUMPAD2: return KeyboardKey::KP_2;
  // case VK_NUMPAD3: return KeyboardKey::KP_3;
  // case VK_NUMPAD4: return KeyboardKey::KP_4;
  // case VK_NUMPAD5: return KeyboardKey::KP_5;
  // case VK_NUMPAD6: return KeyboardKey::KP_6;
  // case VK_NUMPAD7: return KeyboardKey::KP_7;
  // case VK_NUMPAD8: return KeyboardKey::KP_8;
  // case VK_NUMPAD9: return KeyboardKey::KP_9;
  // case VK_DECIMAL: return KeyboardKey::KP_DECIMAL;
  // case VK_DIVIDE: return KeyboardKey::KP_DIVIDE;
  // case VK_MULTIPLY: return KeyboardKey::KP_MULTIPLY;
  // case VK_SUBTRACT: return KeyboardKey::KP_SUBTRACT;
  // case VK_ADD: return KeyboardKey::KP_ADD;
  default:
    return KeyboardKey::Null;
  }
}