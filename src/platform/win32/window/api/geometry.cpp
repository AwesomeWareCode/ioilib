#include "../window.hpp"

Vec2 Win32Window::position() {
  RECT rect;
  GetWindowRect(mHWND, &rect);
  return Vec2(rect.left, rect.top);
}
void Win32Window::set_position(Vec2 pos) {
  SetWindowPos(mHWND, NULL, pos.x, pos.y, 0, 0,
               SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}
void Win32Window::set_window_size(int width, int height) {
  // width/height are the client area, SetWindowPos wants the whole window.
  RECT rect = {0, 0, width, height};
  AdjustWindowRectEx(&rect, mStyle, FALSE, mExStyle);
  SetWindowPos(mHWND, NULL, 0, 0, rect.right - rect.left,
               rect.bottom - rect.top,
               SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
  // WM_SIZE updates these too, but do it now so the renderer sees the new
  // size this frame.
  mWidth = width;
  mHeight = height;
}
