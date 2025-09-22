#include "../window.hpp"
#include "ioilib/utils/print.hpp"

#define CHECK_STATUS(en, bitwise) (mMouseButtonMap[(int)en] & bitwise) == bitwise 

bool Win32Window::is_mouse_button_pressed(MouseButton button) {
  return CHECK_STATUS(button, BITWISE_BUTTON_PRESSED);
}
bool Win32Window::is_mouse_button_down(MouseButton button) {
	return CHECK_STATUS(button, BITWISE_BUTTON_DOWN);
}
bool Win32Window::is_mouse_button_released(MouseButton button) {
	return CHECK_STATUS(button, BITWISE_BUTTON_RELEASED);
}
Vec2 Win32Window::get_mouse_position() {
  return mMousePos;
}
Vec2 Win32Window::get_mouse_delta() {
  return mMouseDelta;
}
Vec2 Win32Window::get_mouse_wheel_move() {
  return Vec2(0, 0);
}
void Win32Window::set_mouse_cursor(MouseCursor cursor) {
  LPCTSTR lcursor = IDC_ARROW;
  switch(cursor) {
  case MouseCursor::IBeam: 
	  lcursor = IDC_IBEAM;
	  break;
  case MouseCursor::Crosshair: 
	  lcursor = IDC_CROSS;
	  break;
  case MouseCursor::PointingHand: 
	  lcursor = IDC_HAND;
	  break;
  case MouseCursor::ResizeEW: 
	  lcursor = IDC_SIZEWE;
	  break;
  case MouseCursor::ResizeNS: 
	  lcursor = IDC_SIZENS;
	  break;
  case MouseCursor::ResizeNWSE: 
	  lcursor = IDC_SIZENWSE;
	  break;
  case MouseCursor::ResizeNESW:
	  lcursor = IDC_SIZENESW;
	  break;
  case MouseCursor::ResizeAll:
	  lcursor = IDC_SIZEALL;
	  break;
  case MouseCursor::NotAllowed:
	  lcursor = IDC_NO;
	  break;
  }
  mCursor = LoadCursor(NULL, lcursor);
  SetCursor(mCursor);
}