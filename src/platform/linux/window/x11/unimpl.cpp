#if defined(IOILIB_DEBUG) && !defined(IOILIB_USE_WGPU) && defined(HAS_XCB)
#include "ioilib/utils/print.hpp"
#include "window.hpp"

bool X11Window::is_fullscreen() { println("unimplemented"); };
bool X11Window::is_hidden() { println("unimplemented"); };
bool X11Window::is_minimized() { println("unimplemented"); };
bool X11Window::is_maximized() { println("unimplemented"); };
void X11Window::toggle_fullscreen() { println("unimplemented"); };
void X11Window::toggle_borderless_windowed() { println("unimplemented"); };
void X11Window::maximize() { println("unimplemented"); };
void X11Window::minimize() { println("unimplemented"); };
void X11Window::restore() { println("unimplemented"); };
void X11Window::set_window_icon(Image image) { println("unimplemented"); };
void X11Window::set_window_title(std::string title) {
  println("unimplemented");
};

void X11Window::take_screenshot(std::string fileName) {
  panic("unimplemented");
};
void X11Window::open_url(std::string url) { panic("unimplemented"); };
#endif
