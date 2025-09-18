#pragma once

#include "../../../shared/window.hpp"
#include "ioilib/types.hpp"
#include "protocol/cursor-shape-v1.hpp"
#include "protocol/wayland-protocol.hpp"
#include "protocol/xdg-decoration-v1.hpp"
#include "protocol/xdg-shell-client-protocol.hpp"
#include <cstdint>
#include <ioilib/window.hpp>
#include <linux/input-event-codes.h>
#include <string>
#include <unordered_map>
#include <xkbcommon/xkbcommon.h>

class WaylandWindow : public WindowWithVulkan {
  void *mWaylandLib = nullptr;

  WindowFlags mFlags;
  int mWidth = 640;
  int mHeight = 480;
  struct xdg_surface *mXDGSurface = nullptr;
  struct wl_registry *mRegistry = nullptr;
  struct wl_display *mDisplay = nullptr;
  struct xdg_toplevel *mXDGTopLevel = nullptr;
  struct wl_seat *mSeat = nullptr;
  struct wl_shm *mShm = nullptr;
  struct wl_compositor *mCompositor = nullptr;
  struct xdg_wm_base *mXDGWMBase = nullptr;
  struct wl_surface *mSurface = nullptr;
  struct wl_shell_surface *mShellSurface = nullptr;
  struct wl_pointer *mPointer = nullptr;
  struct wl_keyboard *mKeyboard = nullptr;
  struct zxdg_decoration_manager_v1 *mDecorationManager = nullptr;
  struct zxdg_toplevel_decoration_v1 *mToplevelDecoration = nullptr;
  struct wp_cursor_shape_manager_v1 *mCursorShape = nullptr;

  struct xkb_context *mXKBContext = nullptr;
  struct xkb_keymap *mXKBKeymap = nullptr;
  struct xkb_state *mXKBState = nullptr;

  std::unordered_map<unsigned int, uint8_t> mKeyStateMap;

  uint8_t mMouseButtonMap[7] = {0};
  Vec2 mMousePosition = Vec2(0, 0);
  Vec2 mMouseDelta = Vec2(0, 0);
  Vec2 mMouseWheelMove = Vec2(0, 0);

  int mMouseEnterSerial = 0;

  vkb::Instance mVKBInst;
  VkSurfaceKHR mVKSurface;

  struct xdg_surface_listener mXDGSurfaceListener = {
      .configure = xdg_surface_handle_configure};
  struct wl_pointer_listener mPointerListener = {
      .enter = pointer_enter,
      .leave = pointer_leave,
      .motion = pointer_motion,
      .button = pointer_button,
      .axis = pointer_axis,
      .frame = pointer_frame,
  };
  struct xdg_toplevel_listener mXDGToplevelListener = {
      .configure = xdg_toplevel_configure, .close = xdg_toplevel_handle_close};
  struct xdg_wm_base_listener mXDGWMBaseListener = {
      .ping = xdg_wm_base_handle_ping};
  struct wl_seat_listener mSeatListener = (wl_seat_listener){
      .capabilities = seat_handle_capabilities, .name = seat_name};
  struct wl_registry_listener mRegistryListener = {
      .global = handle_global, .global_remove = handle_global_remove};
  struct wl_keyboard_listener mKeyboardListener = {
      .keymap = keyboard_handle_keymap,
      .enter = keyboard_handle_enter,
      .leave = keyboard_handle_leave,
      .key = keyboard_handle_key,
      .modifiers = keyboard_handle_modifiers,
      .repeat_info = keyboard_handle_repeat_info,
  };
  struct wl_shell_surface_listener mShellSurfaceListener = {
      .ping = shell_surface_ping,
      .configure = shell_surface_configure,
      .popup_done = shell_surface_popup_done};
  struct zxdg_toplevel_decoration_v1_listener mDecorationListener = {
      .configure = decoration_configure,
  };

  static void handle_global(void *data, struct wl_registry *registry,
                            uint32_t name, const char *interface,
                            uint32_t version);
  static void handle_global_remove(void *data, struct wl_registry *registry,
                                   uint32_t name);
  static void xdg_surface_handle_configure(void *data,
                                           struct xdg_surface *xdg_surface,
                                           uint32_t serial);
  static void pointer_button(void *data, struct wl_pointer *pointer,
                             uint32_t serial, uint32_t time, uint32_t button,
                             uint32_t state);
  static void pointer_enter(void *, struct wl_pointer *, uint32_t,
                            struct wl_surface *, wl_fixed_t, wl_fixed_t);
  static void pointer_leave(void *, struct wl_pointer *, uint32_t,
                            struct wl_surface *);
  static void pointer_motion(void *, struct wl_pointer *, uint32_t, wl_fixed_t,
                             wl_fixed_t);
  static void pointer_axis(void *, struct wl_pointer *, uint32_t, uint32_t,
                           wl_fixed_t);
  static void xdg_toplevel_handle_close(void *data,
                                        struct xdg_toplevel *xdg_toplevel);
  static void xdg_toplevel_configure(void *data,
                                     struct xdg_toplevel *xdg_toplevel,
                                     int32_t width, int32_t height,
                                     struct wl_array *states);
  static void xdg_wm_base_handle_ping(void *data,
                                      struct xdg_wm_base *xdg_wm_base,
                                      uint32_t serial);
  static void seat_handle_capabilities(void *data, struct wl_seat *seat,
                                       uint32_t capabilities);
  static void seat_name(void *data, struct wl_seat *seat, const char *name);
  static void keyboard_handle_keymap(void *data, struct wl_keyboard *keyboard,
                                     uint32_t format, int fd, uint32_t size);
  static void keyboard_handle_enter(void *data, struct wl_keyboard *keyboard,
                                    uint32_t serial, struct wl_surface *surface,
                                    struct wl_array *keys);
  static void keyboard_handle_leave(void *data, struct wl_keyboard *keyboard,
                                    uint32_t serial,
                                    struct wl_surface *surface);
  static void keyboard_handle_key(void *data, struct wl_keyboard *keyboard,
                                  uint32_t serial, uint32_t time, uint32_t key,
                                  uint32_t state);
  static void keyboard_handle_modifiers(void *data,
                                        struct wl_keyboard *keyboard,
                                        uint32_t serial,
                                        uint32_t mods_depressed,
                                        uint32_t mods_latched,
                                        uint32_t mods_locked, uint32_t group);
  static void keyboard_handle_repeat_info(void *data,
                                          struct wl_keyboard *keyboard,
                                          int rate, int delay);
  static void shell_surface_ping(void *data,
                                 struct wl_shell_surface *shell_surface,
                                 uint32_t serial);
  static void shell_surface_configure(void *data,
                                      struct wl_shell_surface *shell_surface,
                                      uint32_t edges, int32_t width,
                                      int32_t height);
  static void shell_surface_popup_done(void *data,
                                       struct wl_shell_surface *shell_surface);

  static void pointer_frame(void *data, struct wl_pointer *wl_pointer) {};

  static void decoration_configure(
      void *data,
      struct zxdg_toplevel_decoration_v1 *zxdg_toplevel_decoration_v1,
      uint32_t mode);

  static void logger(const char *fmt, va_list args);

  bool configured = false;
  bool running = true;
  void *shm_data = nullptr;

  bool flush_display();

public:
  WaylandWindow(std::string title, WindowFlags flags, int width, int height);
  ~WaylandWindow();
  WaylandWindow(const WaylandWindow &) = delete;
  WaylandWindow &operator=(const WaylandWindow &) = delete;
  Renderer *get_renderer(size_t idx) override;
  void prepare() override;
  void finish() override;
  int width() override;
  int height() override;
  WindowFlags flags() override { return this->mFlags; };
  void set_flags(WindowFlags flags) override { this->mFlags = flags; };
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
  vkb::Instance vkb() override;
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;
  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;
};