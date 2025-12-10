#ifdef IOILIB_DEBUG
#include "ioilib/utils/print.hpp"
#include "window.hpp"

bool X11Window::is_fullscreen() { panic("unimplemented"); };
bool X11Window::is_hidden() { panic("unimplemented"); };
bool X11Window::is_minimized() { panic("unimplemented"); };
bool X11Window::is_maximized() { panic("unimplemented"); };
bool X11Window::is_focused() { panic("unimplemented"); };
void X11Window::toggle_fullscreen() { panic("unimplemented"); };
void X11Window::toggle_borderless_windowed() { panic("unimplemented"); };
void X11Window::maximize() { panic("unimplemented"); };
void X11Window::minimize() { panic("unimplemented"); };
void X11Window::restore() { panic("unimplemented"); };
void X11Window::set_window_icon(Image image) { panic("unimplemented"); };
void X11Window::set_window_title(std::string title) { panic("unimplemented"); };

void X11Window::set_window_opacity(float opacity) { panic("unimplemented"); };
std::vector<uint8_t> X11Window::get_clipboard_contents() {
  panic("unimplemented");
};

void X11Window::take_screenshot(std::string fileName) {
  panic("unimplemented");
};
void X11Window::open_url(std::string url) { panic("unimplemented"); };
#endif
