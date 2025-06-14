#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <memory>
#include <stdbool.h>
#include <stdlib.h>
#include <string>
#include <sys/mman.h>
#include <unistd.h>
#include <vector>
#include <vulkan/vulkan_core.h>

#ifdef __linux__
// #include <linux/input-event-codes.h>

// #include <wayland-client-protocol.h>
// #include <wayland-client.h>
// #include <wayland-egl.h>
#endif

#pragma once

int get_monitor_count();
int get_current_monitor();
Vec2 get_monitor_position(int monitor);
int get_monitor_width(int monitor);
int get_monitor_height(int monitor);
int get_monitor_physical_width(int monitor);
int get_monitor_physical_height(int monitor);
int get_monitor_refresh_rate(int monitor);
std::string get_monitor_name(int monitor);

class WindowFlags {
public:
  bool vsyncHint : 1;              // try enabling V-Sync on GPU
  bool fullscreenMode : 1;         // run program in fullscreen
  bool windowResizable : 1;        // allow resizable window
  bool windowUndecorated : 1;      // disable window decoration (frame and
                                   // buttons)
  bool windowHidden : 1;           // hide window
  bool windowMinimized : 1;        // minimize window (iconify)
  bool windowMaximized : 1;        // maximize window (expanded to monitor)
  bool windowUnfocused : 1;        // window non focused
  bool windowTopmost : 1;          // window always on top
  bool windowAlwaysRun : 1;        // allow windows running while minimized
  bool windowTransparent : 1;      // allow transparent framebuffer
  bool windowHighDPI : 1;          // support HighDPI
  bool windowMousePassthrough : 1; // support mouse passthrough: 1;
                                   // only supported when WindowUNDECORATED
  bool borderlessWindowedMode : 1; // run program in borderless
                                   // windowed
                                   // mode
  bool MSAA4XHint : 1;             // try enabling MSAA 4X
  bool interlacedHint : 1;         // try enabling interlaced video format
                                   // (for V3D)
};

/// Information about a GPU in the system.
class GPUInfo {
public:
  size_t idx;
  std::string name;

  GPUInfo(size_t idx, std::string name) : idx(idx), name(name) {};
};

class Window {
public:
  /// Grab the renderer that the Window will use, using the nth gpu.
  virtual Renderer *get_renderer(size_t gpu_idx) = 0;

  /// Prepare the window for the following code. Called at the beginning of the
  /// game loop.
  virtual void prepare() = 0;

  /// Consider the window finished with any tasks. Called at the end of the game
  /// loop.
  virtual void finish() = 0;

  /// Get the width of the window
  virtual int width() = 0;

  /// Get the height of the window
  virtual int height() = 0;

  /// Get the Window's flags
  virtual WindowFlags flags() = 0;

  /// Set the window's flags
  virtual void set_flags(WindowFlags flags) = 0;

  /// Get whether the window is closing
  virtual bool should_close() = 0;
  /// Get whether the window is fullscreen
  virtual bool is_fullscreen() = 0;
  /// Get whether the window is hidden
  virtual bool is_hidden() = 0;
  /// Get whether the window is minimized
  virtual bool is_minimized() = 0;
  /// Get whether the window is maximized
  virtual bool is_maximized() = 0;
  /// Get whether the window is focused.
  virtual bool is_focused() = 0;
  /// Toggle fullscreen
  virtual void toggle_fullscreen() = 0;
  /// Make the window borderless
  virtual void toggle_borderless_windowed() = 0;
  /// Maximize the window
  virtual void maximize() = 0;
  /// Minimize it
  virtual void minimize() = 0;
  /// Restore the window from being minimized
  virtual void restore() = 0;
  /// Set the window's icon
  virtual void set_window_icon(Image image) = 0;
  /// Set the window title
  virtual void set_window_title(std::string title) = 0;
  /// Change what monitor the window is on
  virtual void set_window_monitor(int monitor) = 0;
  /// Set the minimum size of the window
  virtual void set_window_min_size(int width, int height) = 0;
  /// Set the maximum size of the window
  virtual void set_window_max_size(int width, int height) = 0;
  /// Set the window's size
  virtual void set_window_size(int width, int height) = 0;
  /// Set the window's opacity
  virtual void set_window_opacity(float opacity) = 0;
  /// Get the window's current position
  virtual Vec2 get_window_position() = 0;
  /// Set the window's current position
  virtual void set_window_position(Vec2 pos) = 0;
  /// Get the user's clipboard contents
  virtual std::vector<uint8_t> get_clipboard_contents() = 0;
  /// Is this key pressed?
  virtual bool is_key_pressed(KeyboardKey key) = 0;
  /// Is this key pressed? (repeat)
  virtual bool is_key_pressed_repeat(KeyboardKey key) = 0;
  /// Is this key held down?
  virtual bool is_key_down(KeyboardKey key) = 0;
  /// Was this key released?
  virtual bool is_key_released(KeyboardKey key) = 0;
  /// Get the name of the key
  virtual std::string get_key_name(KeyboardKey key) = 0;
  /// Set the key that exits the window
  virtual void set_exit_key(KeyboardKey key) = 0;
  /// Checks if a gamepad is avaliable
  virtual bool is_gamepad_avaliable(int gamepad) = 0;
  /// Gets the name of this gamepad.
  virtual std::string get_gamepad_name(int gamepad) = 0;
  /// Check if this gamepad button is pressed
  virtual bool is_gamepad_button_pressed(int gamepad, GamepadButton button) = 0;
  /// Check if this gamepad button is held down
  virtual bool is_gamepad_button_down(int gamepad, GamepadButton button) = 0;
  /// Check if this gamepad button is released
  virtual bool is_gamepad_button_released(int gamepad,
                                          GamepadButton button) = 0;
  /// Get the number of axises on this keypad
  virtual int get_gamepad_axis_count(int gamepad) = 0;
  /// Get the movement of this axis
  virtual float get_gamepad_axis_movement(int gamepad, GamepadAxis axis) = 0;
  /// Vibrate the gamepad
  virtual void set_gamepad_vibration(int gamepad, float leftMotor,
                                     float rightMotor, float duration) = 0;
  /// Is this mouse button pressed?
  virtual bool is_mouse_button_pressed(MouseButton button) = 0;
  /// Is this mouse button held down?
  virtual bool is_mouse_button_down(MouseButton button) = 0;
  /// Is this mouse button released?
  virtual bool is_mouse_button_released(MouseButton button) = 0;
  /// Get the position of the mouse in the window
  virtual Vec2 get_mouse_position() = 0;
  /// Get the difference in position between the mouse's current position and
  /// last position
  virtual Vec2 get_mouse_delta() = 0;
  /// Get the mouse wheel's movement.
  virtual Vec2 get_mouse_wheel_move() = 0;
  /// Set the mouse cursor
  virtual void set_mouse_cursor(int cursor) = 0;
  /// Get the position of the user's finger
  virtual Vec2 get_touch_position(int index) = 0;
  /// Get touch point identifier for given index.
  virtual int get_touch_point_id(int index) = 0;
  /// Get the number of touch points.
  virtual int get_touch_point_count() = 0;

  /// Take a screenshot of the current game.
  virtual void take_screenshot(std::string fileName) = 0;
  /// Open this URL in the user's preferred browser.
  virtual void open_url(std::string url) = 0;

  /// Fetch a list of all the GPUs.
  virtual std::vector<GPUInfo> get_gpus() = 0;
};

class WindowBuilder {
private:
  WindowFlags mFlags;
  int mWidth = 1024;
  int mHeight = 768;

public:
  static WindowBuilder init();

  WindowBuilder &vsync_hint();        // try enabling V-Sync on GPU
  WindowBuilder &fullscreen_mode();   // run program in fullscreen
  WindowBuilder &resizable();         // allow resizable window
  WindowBuilder &undecorated();       // disable window decoration
                                      // (frame and buttons)
  WindowBuilder &hidden();            // hide window
  WindowBuilder &minimized();         // minimize window (iconify)
  WindowBuilder &maximized();         // maximize window (expanded to monitor)
  WindowBuilder &unfocused();         // window non focused
  WindowBuilder &topmost();           // window always on top
  WindowBuilder &always_run();        // allow windows running while minimized
  WindowBuilder &transparent();       // allow transparent framebuffer
  WindowBuilder &high_dpi();          // support HighDPI
  WindowBuilder &mouse_passthrough(); // support mouse passthrough: 1;
                                      // only supported when WindowUNDECORATED
  WindowBuilder &borderless();        // run program in borderless
                                      // windowed
                                      // mode
  WindowBuilder &msaa_4x_hint();      // try enabling MSAA 4X
  WindowBuilder &interlaced_hint();   // try enabling interlaced
  // video format (for V3D)

  WindowBuilder &width(int width);
  WindowBuilder &height(int height);
  Window *build(std::string title);
};
