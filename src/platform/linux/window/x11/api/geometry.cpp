#if defined(IOILIB_DEBUG) && !defined(IOILIB_USE_WGPU) && defined(HAS_XCB)
#include "ioilib/utils/print.hpp"

#include "../window.hpp"
#include <xcb/xcb.h>
#include <xcb/xcb_icccm.h>
#include <xcb/xproto.h>

void X11Window::set_window_min_size(int width, int height) {
  xcb_size_hints_t hints = {};
  xcb_icccm_size_hints_set_min_size(&hints, width, height);
  xcb_icccm_set_wm_size_hints(mConn, mWindow, XCB_ATOM_WM_NORMAL_HINTS, &hints);
  xcb_flush(mConn);
};
void X11Window::set_window_max_size(int width, int height) {
  xcb_size_hints_t hints = {};
  xcb_icccm_size_hints_set_max_size(&hints, width, height);
  xcb_icccm_set_wm_size_hints(mConn, mWindow, XCB_ATOM_WM_NORMAL_HINTS, &hints);
  xcb_flush(mConn);
};
void X11Window::set_window_size(int width, int height) {
  xcb_size_hints_t hints = {};

  xcb_icccm_size_hints_set_max_size(&hints, width, height);

  xcb_icccm_set_wm_size_hints(mConn, mWindow, XCB_ATOM_WM_NORMAL_HINTS, &hints);

  xcb_flush(mConn);

  mWidth = width;
  mHeight = height;
};
// Vec2 X11Window::get_window_position() { return mPosition; };
// void X11Window::set_window_position(Vec2 pos) { panic("unimplemented"); };
#endif
