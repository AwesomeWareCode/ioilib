#pragma once

#include "../../shared/window.hpp"
#include "ioilib/window.hpp"
#include <cstddef>
#include <windows.h>
#include <windowsx.h>

class Win32Window : public WindowWithVulkan {
  WNDCLASS mWndClass = {};
  HWND mHWND;

  std::string mTitle;
  int mWidth;
  int mHeight;
  WindowFlags mFlags;
  bool mRunning = true;

  vkb::Instance mVKBInst;
  VkSurfaceKHR mVKSurface;

  RAWINPUT* mRawInput;
  int mRawInputSize = -1;
  Vec2 mMousePos = Vec2(0,0);
  Vec2 mMouseDelta = Vec2(0, 0);
  uint8_t mMouseButtonMap[3] = { 0 };

  HCURSOR mCursor;

  std::unordered_map<unsigned int, uint8_t> mKeyStateMap;

  void panicWinError(const char *file, int);
  static long long winProc(HWND__ *, unsigned int, WPARAM, LPARAM);

  void handleMouseMove(WPARAM param1, LPARAM param2);
  void handleMouseButton(int msg, WPARAM param1, LPARAM param2);
  void handleRawInput(WPARAM param1, LPARAM param2);

  void handleKeyEvent(int msg, WPARAM param1, LPARAM param2);

public:
  Win32Window(std::string title, WindowFlags flags, int width, int height);
  ~Win32Window();

  Renderer *get_renderer(size_t gpu_idx) override;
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
  bool is_focused() override;
  void toggle_fullscreen() override;
  void toggle_borderless_windowed() override;
  void maximize() override;
  void minimize() override;
  void restore() override;
  void set_window_icon(Image image) override;
  void set_window_title(std::string title) override;
  void set_window_monitor(int monitor) override;
  void set_window_min_size(int width, int height) override;
  void set_window_max_size(int width, int height) override;
  void set_window_size(int width, int height) override;
  void set_window_opacity(float opacity) override;
  Vec2 get_window_position() override;
  void set_window_position(Vec2 pos) override;
  std::vector<uint8_t> get_clipboard_contents() override;
  bool is_key_pressed(KeyboardKey key) override;
  bool is_key_down(KeyboardKey key) override;
  bool is_key_released(KeyboardKey key) override;
  std::string get_key_name(KeyboardKey key) override;
  bool is_gamepad_avaliable(int gamepad) override;
  std::string get_gamepad_name(int gamepad) override;
  bool is_gamepad_button_pressed(int gamepad, GamepadButton button) override;
  bool is_gamepad_button_down(int gamepad, GamepadButton button) override;
  bool is_gamepad_button_released(int gamepad, GamepadButton button) override;
  int get_gamepad_axis_count(int gamepad) override;
  float get_gamepad_axis_movement(int gamepad, GamepadAxis axis) override;
  void set_gamepad_vibration(int gamepad, float leftMotor, float rightMotor,
                             float duration) override;
  bool is_mouse_button_pressed(MouseButton button) override;
  bool is_mouse_button_down(MouseButton button) override;
  bool is_mouse_button_released(MouseButton button) override;
  Vec2 get_mouse_position() override;
  Vec2 get_mouse_delta() override;
  Vec2 get_mouse_wheel_move() override;
  void set_mouse_cursor(MouseCursor cursor) override;
  Vec2 get_touch_position(int index) override;
  int get_touch_point_id(int index) override;
  int get_touch_point_count() override;
  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;

  vkb::Instance vkb() override;
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;
};

extern HINSTANCE gInstance;