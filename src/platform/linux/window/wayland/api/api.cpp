#include "../window.hpp"
#include "ioilib/utils/print.hpp"
#include <stdexcept>
#include <vector>

bool WaylandWindow::is_fullscreen() {
  panic("is_fullscreen unimplemented on wayland");
}
bool WaylandWindow::is_hidden() { panic("is_hidden unimplemented on wayland"); }
bool WaylandWindow::is_minimized() {
  panic("is_minimized unimplemented on wayland");
}
bool WaylandWindow::is_maximized() {
  panic("is_maximized unimplemented on wayland");
}
bool WaylandWindow::is_focused() {
  panic("is_focused unimplemented on wayland");
}
void WaylandWindow::toggle_fullscreen() {
  panic("toggle_fullscreen unimplemented on wayland");
}
void WaylandWindow::toggle_borderless_windowed() {
  panic("toggle_borderless_windowed unimplemented on wayland");
}
void WaylandWindow::maximize() { panic("maximize unimplemented on wayland"); }
void WaylandWindow::minimize() { panic("minimize unimplemented on wayland"); }
void WaylandWindow::restore() { panic("restore unimplemented on wayland"); }
void WaylandWindow::set_window_icon(Image image) {
  panic("set_window_icon unimplemented on wayland");
}
void WaylandWindow::set_window_title(std::string title) {
  panic("set_window_title unimplemented on wayland");
}

void WaylandWindow::set_window_opacity(float opacity) {
  panic("set_window_opacity unimplemented on wayland");
}

std::vector<uint8_t> WaylandWindow::get_clipboard_contents() {
  panic("get_clipboard_contents unimplemented on wayland");
}
void WaylandWindow::take_screenshot(std::string fileName) {
  panic("vulkan renderer doesn't implement take_screenshot");
};
void WaylandWindow::open_url(std::string url) {
  panic("vulkan renderer doesn't implement open_url");
};
