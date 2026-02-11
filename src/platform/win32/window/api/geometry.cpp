#include "../window.hpp"

Vec2 Win32Window::position() {
  RECT rect;
  GetWindowRect(mHWND, &rect);
  return Vec2(rect.left, rect.top);
}
void Win32Window::set_position(Vec2 pos) {
  RECT rect;
  GetWindowRect(mHWND, &rect);
  SetWindowPos(mHWND, NULL, pos.x, pos.y, rect.right - rect.left,
               rect.bottom - rect.top, 0);
}
