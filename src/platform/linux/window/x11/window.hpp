#pragma once

#include "../../../shared/window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/window.hpp"
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <xcb/xcb.h>
#include <xcb/xcb_errors.h>
#include <xcb/xcb_keysyms.h>

class X11Window : public WindowWithVulkan {
  WindowFlags mFlags;

  Vec2 mPosition = Vec2(0, 0);
  int mWidth = 1024;
  int mHeight = 768;

  xcb_connection_t *mConn;
  xcb_screen_t *mScreen;
  xcb_window_t mWindow = -1;
  xcb_generic_event_t *mEvent = nullptr;
  vkb::Instance mVKBInst;
  VkSurfaceKHR mVKSurface;

  xcb_key_symbols_t *mSyms;
  xcb_errors_context_t *mXcbError;

  std::unordered_map<unsigned int, uint8_t> mKeyStateMap;

  void event_handle(uint8_t ev_type);
  uint8_t mMouseButtonMap[7] = {0};
  Vec2 mMousePosition = Vec2(0, 0);
  Vec2 mMouseDelta = Vec2(0, 0);
  Vec2 mMouseWheelMove = Vec2(0, 0);

  struct xkb_context *mXKBContext = nullptr;
  struct xkb_keymap *mXKBKeymap = nullptr;
  struct xkb_state *mXKBState = nullptr;

public:
  X11Window(std::string title, WindowFlags flags, int width, int height);
  ~X11Window();

  Renderer *get_renderer(size_t idx) override;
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
