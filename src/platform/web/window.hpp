#pragma once

#include "../shared/window.hpp"
#include "ioilib/window.hpp"

#include <emscripten.h>
#include <emscripten/html5.h>

#include <GLES3/gl3.h>

class WebWindow : public WindowWithGL {
  WindowFlags mFlags;
  int mWidth;
  int mHeight;

  EMSCRIPTEN_WEBGL_CONTEXT_HANDLE mContext;

public:
  WebWindow(std::string title, WindowFlags flags, int width, int height);
  ~WebWindow() override;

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
  void gl_swap_buffers() override;
  void gl_make_current() override;

  bool is_key_pressed(KeyboardKey key) override;
  bool is_key_down(KeyboardKey key) override;
  bool is_key_released(KeyboardKey key) override;
  bool is_mouse_button_pressed(MouseButton button) override;
  bool is_mouse_button_down(MouseButton button) override;
  bool is_mouse_button_released(MouseButton button) override;

  std::vector<GPUInfo> get_gpus() override;
  Renderer *get_renderer(size_t idx, Renderer::Type ty) override;

  void loop(void (*func)()) override;

  Window::Backend backend() override { return Window::Backend::Emscripten; };
};
