#pragma once

#include "../../shared/window.hpp"
#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include <cstddef>
#include <windows.h>
#include <windowsx.h>
#include <wingdi.h>

#include <GL/gl.h>
#include <GL/glu.h>

class Win32Window : public DesktopPlatform {
  WNDCLASS mWndClass = {};
  HWND mHWND;

  HMODULE mGLLib;
  HDC mHDC;
  HGLRC mGLRC;

  std::string mTitle;
  int mWidth;
  int mHeight;
  WindowFlags mFlags;
  bool mRunning = true;

  vkInstanceHolder mVkInstanceHolder;
  VkSurfaceKHR mVKSurface;

  RAWINPUT *mRawInput;
  int mRawInputSize = -1;
  Vec2 mMousePos = Vec2(0, 0);
  Vec2 mMouseDelta = Vec2(0, 0);

  HCURSOR mCursor;
  HGLRC (*wglCreateContext)(HDC unnamedParam1);
  BOOL (*wglMakeCurrent)(HDC unnamedParam1, HGLRC unnamedParam2);
  BOOL (*wglDeleteContext)(HGLRC unnamedParam1);
  PROC (*wglGetProcAddress)(LPCSTR unnamedParam1);
  bool (*SwapBuffers)(HDC);

  void panicWinError(const char *file, int);
  static long long winProc(HWND__ *, unsigned int, WPARAM, LPARAM);

  void handleMouseMove(WPARAM param1, LPARAM param2);
  void handleMouseButton(int msg, WPARAM param1, LPARAM param2);
  void handleRawInput(WPARAM param1, LPARAM param2);

  void handleKeyEvent(int msg, WPARAM param1, LPARAM param2);

public:
  Win32Window(std::string title, WindowFlags flags, int width, int height);
  ~Win32Window() override;

  void prepare() override;
  void finish() override;
  int width() override;
  int height() override;
  WindowFlags flags() override;
  void set_flags(WindowFlags flags) override;
  bool should_close() override;
  bool is_fullscreen() override;
  bool is_hidden() override;
  bool is_minimized() override;
  bool is_maximized() override;
  void toggle_fullscreen() override;
  void toggle_borderless_windowed() override;
  void maximize() override;
  void minimize() override;
  void restore() override;
  void set_window_icon(Image image) override;
  void set_window_title(std::string title) override;
  void set_window_min_size(int width, int height) override;
  void set_window_max_size(int width, int height) override;
  void set_window_size(int width, int height) override;
  Vec2 position() override;
  void set_position(Vec2 pos) override;
  Vec2 get_mouse_position() override;
  Vec2 get_mouse_delta() override;
  Vec2 get_mouse_wheel_move() override;
  void set_mouse_cursor(MouseCursor cursor) override;

  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;

  bool gl_setup() override;

  void gl_swap_buffers() override { this->SwapBuffers(mHDC); };
  void gl_make_current() override { this->wglMakeCurrent(NULL, NULL); };

  // vkb::Instance vkb() override;
  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;
};

extern HINSTANCE gInstance;
