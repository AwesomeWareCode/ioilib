#include "../window.hpp"
#include "ioilib/utils/print.hpp"
#include <vector>

bool WaylandWindow::is_fullscreen() { return mFlags.fullscreenMode; }
bool WaylandWindow::is_hidden() { return mFlags.windowHidden; }
bool WaylandWindow::is_minimized() { return mFlags.windowMinimized; }
bool WaylandWindow::is_maximized() { return mFlags.windowMaximized; }
bool WaylandWindow::is_focused() {
  panic("is_focused unimplemented on wayland");
}
void WaylandWindow::toggle_fullscreen() {
  mFlags.fullscreenMode = !mFlags.fullscreenMode;
  this->apply_flags();
}
void WaylandWindow::toggle_borderless_windowed() {
  mFlags.windowUndecorated = !mFlags.windowUndecorated;
  this->apply_flags();
}
void WaylandWindow::maximize() {
  mFlags.windowMaximized = true;
  this->apply_flags();
}
void WaylandWindow::minimize() {
  mFlags.windowMinimized = true;
  this->apply_flags();
}
void WaylandWindow::restore() {
  this->set_window_size(mLastKnownWidth, mLastKnownHeight);
}
void WaylandWindow::set_window_icon(Image image) {
  panic("set_window_icon unimplemented on wayland");
}
void WaylandWindow::set_window_title(std::string title) {
  xdg_toplevel_set_title(mXDGTopLevel, title.c_str());
}

void WaylandWindow::set_window_opacity(float opacity) {
  // panic("set_window_opacity unimplemented on wayland");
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
