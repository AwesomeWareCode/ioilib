#ifdef IOILIB_DEBUG
#include "../window.hpp"
#include "ioilib/utils/print.hpp"

std::string X11Window::get_key_name(KeyboardKey key) {
  panic("get_key_name unimplemented on wayland");
}
#endif
