#if defined(IOILIB_DEBUG) && defined(HAS_XCB)
#pragma once

#include "../../../shared/window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/window.hpp"
#include <EGL/egl.h>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <xcb/xcb.h>
#include <xcb/xcb_errors.h>
#include <xcb/xcb_keysyms.h>

class X11Window : public DesktopPlatform {
  WindowFlags mFlags;

  Vec2 mPosition = Vec2(0, 0);
  int mWidth = 1024;
  int mHeight = 768;

  xcb_connection_t *mConn;
  xcb_screen_t *mScreen;
  xcb_window_t mWindow = -1;
  xcb_generic_event_t *mEvent = nullptr;
  vkInstanceHolder mVkInstanceHolder;
  VkSurfaceKHR mVKSurface;

  xcb_key_symbols_t *mSyms;
  xcb_errors_context_t *mXcbError;

  void event_handle(uint8_t ev_type);
  Vec2 mMousePosition = Vec2(0, 0);
  Vec2 mMouseDelta = Vec2(0, 0);
  Vec2 mMouseWheelMove = Vec2(0, 0);

  struct xkb_context *mXKBContext = nullptr;
  struct xkb_keymap *mXKBKeymap = nullptr;
  struct xkb_state *mXKBState = nullptr;

  EGLNativeWindowType mEGLWindowNative;
  EGLDisplay mEGLDisplay;
  EGLContext mEGLContext;
  EGLSurface mEGLSurface;
  EGLConfig mEGLConfig;

  void *mGLLib;
  EGLBoolean (*m_eglGetConfigs)(EGLDisplay display, EGLConfig *configs,
                                EGLint config_size, EGLint *num_config);
  EGLBoolean (*m_eglInitialize)(EGLDisplay display, EGLint *major,
                                EGLint *minor);
  EGLContext (*m_eglCreateContext)(EGLDisplay display, EGLConfig config,
                                   EGLContext share_context,
                                   EGLint const *attrib_list);
  EGLBoolean (*m_eglMakeCurrent)(EGLDisplay display, EGLSurface draw,
                                 EGLSurface read, EGLContext context);
  void *(*m_eglGetProcAddress)(char const *procname);
  EGLBoolean (*m_eglSwapBuffers)(EGLDisplay display, EGLSurface surface);
  EGLBoolean (*m_eglSwapInterval)(EGLDisplay display, EGLint interval);
  EGLint (*m_eglGetError)(void);
  EGLBoolean (*m_eglBindAPI)(EGLenum api);
  EGLDisplay (*m_eglGetPlatformDisplayEXT)(EGLenum platform,
                                           void *native_display,
                                           const EGLAttrib *attrib_list);
  EGLSurface (*m_eglCreateWindowSurface)(EGLDisplay display, EGLConfig config,
                                         NativeWindowType native_window,
                                         EGLint const *attrib_list);
  EGLBoolean (*m_eglChooseConfig)(EGLDisplay display, EGLint const *attrib_list,
                                  EGLConfig *configs, EGLint config_size,
                                  EGLint *num_config);

public:
  X11Window(std::string title, WindowFlags flags, int width, int height);
  ~X11Window();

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
  Vec2 position() override { return Vec2(0, 0); };
  void set_position(Vec2 pos) override {};
  Vec2 get_mouse_position() override;
  Vec2 get_mouse_delta() override;
  Vec2 get_mouse_wheel_move() override;
  void set_mouse_cursor(MouseCursor cursor) override;

  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;

  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;
  bool gl_setup() override;

  void gl_swap_buffers() override;
  void gl_make_current() override;

  Window::Backend backend() override { return Window::Backend::X11; }
};
#endif
