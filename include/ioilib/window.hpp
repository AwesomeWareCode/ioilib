#include <ioilib/audio.hpp>
#include <ioilib/gamepad.hpp>
#include <ioilib/renderer.hpp>
#include <ioilib/types.hpp>
#include <ioilib/utils/export.hpp>
#include <stdbool.h>
#include <stdlib.h>
#include <string>
#include <vector>

#pragma once

// int get_monitor_count();
// int get_current_monitor();
// Vec2 get_monitor_position(int monitor);
// int get_monitor_width(int monitor);
// int get_monitor_height(int monitor);
// int get_monitor_physical_width(int monitor);
// int get_monitor_physical_height(int monitor);
// int get_monitor_refresh_rate(int monitor);
// std::string get_monitor_name(int monitor);

class WindowFlags {
public:
  bool vsyncHint : 1;         // try enabling V-Sync on GPU
  bool fullscreenMode : 1;    // run program in fullscreen
  bool windowResizable : 1;   // allow resizable window
  bool windowUndecorated : 1; // disable window decoration (frame and
                              // buttons)
  bool windowHidden : 1;      // hide window
  bool windowMinimized : 1;   // minimize window (iconify)
  bool windowMaximized : 1;   // maximize window (expanded to monitor)
  bool windowUnfocused : 1;   // window non focused
  bool windowTopmost : 1;     // window always on top
  bool windowTransparent : 1; // allow the framebuffer's alpha channel to show
                              // what's behind the window. The compositor
                              // treats the output as premultiplied alpha.
};

/// Information about a GPU in the system.
class GPUInfo {
public:
  size_t idx;
  std::string name;

  GPUInfo(size_t idx, std::string name) : idx(idx), name(name) {};
};

class Window {
protected:
  // Internal state for keeping track of gamepads (which is handled within Rust)
  struct gilrs_state *mGamepadState;
  // Whether gamepads are supported.
  bool mGamepadsSupported = true;
  void internal_gamepad_setup();
  void gamepad_state_update();
  friend class WindowBuilder;

public:
  enum class Backend {
    Unknown = 0,
    X11,
    Wayland,
    Win32,
    KMSDRM,
    Cocoa,
    Emscripten,
  };

  virtual ~Window() {};

  /// Grab the renderer that the Window will use, using the nth gpu.
  virtual Renderer *get_renderer(size_t gpu_idx,
                                 Renderer::Type ty = Renderer::Type::Auto) = 0;

  /// Prepare the window for the following code. Called at the beginning of the
  /// game loop.
  virtual void prepare() = 0;

  /// Consider the window finished with any tasks. Called at the end of the game
  /// loop.
  virtual void finish() = 0;

  /// Get the position of the window
  virtual Vec2 position() = 0;

  /// Set the position of the window
  virtual void set_position(Vec2 v) = 0;

  /// Get the width of the window
  virtual int width() = 0;

  /// Get the height of the window
  virtual int height() = 0;

  /// Get the Window's flags
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  virtual WindowFlags flags() = 0;

  /// Set the window's flags
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  virtual void set_flags(WindowFlags flags) = 0;

  /// Get whether the window is closing
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated(
      "On web platforms, should_close cannot be implemented. Use "
      "Window::loop() instead. Mute this warning with IOILIB_NO_WEB_WARNINGS")]]
#endif
  virtual bool should_close() = 0;
  /// Get whether the window is fullscreen
  virtual bool is_fullscreen() = 0;
  /// Get whether the window is hidden
  virtual bool is_hidden() = 0;
  /// Get whether the window is minimized
  virtual bool is_minimized() = 0;
  /// Get whether the window is maximized
  virtual bool is_maximized() = 0;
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
  /// Set the minimum size of the window
  virtual void set_window_min_size(int width, int height) = 0;
  /// Set the maximum size of the window
  virtual void set_window_max_size(int width, int height) = 0;
  /// Set the window's size
  virtual void set_window_size(int width, int height) = 0;
  /// Is this key pressed?
  virtual bool is_key_pressed(KeyboardKey key) = 0;
  /// Is this key held down?
  virtual bool is_key_down(KeyboardKey key) = 0;
  /// Was this key released?
  virtual bool is_key_released(KeyboardKey key) = 0;

  /// Get the gamepads currently connected to the system.
  IOILIB_EXPORT std::vector<Gamepad *> gamepads();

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
  virtual void set_mouse_cursor(MouseCursor cursor) = 0;

  /// Take a screenshot of the current game.
  virtual void take_screenshot(std::string fileName) = 0;
  /// Open this URL in the user's preferred browser.
  virtual void open_url(std::string url) = 0;

  /// Fetch a list of all the GPUs.
  virtual std::vector<GPUInfo> get_gpus() = 0;

  /// Return whatever backend the window is using
  virtual Window::Backend backend() = 0;

  /// Get the name of the key
  IOILIB_EXPORT std::string get_key_name(KeyboardKey key) {
    switch ((uint32_t)key) {
    case (uint32_t)KeyboardKey::Null:
      return "NULL";
    case (uint32_t)KeyboardKey::APOSTROPHE:
      return "'";
    case (uint32_t)KeyboardKey::COMMA:
      return ",";
    case (uint32_t)KeyboardKey::MINUS:
      return "-";
    case (uint32_t)KeyboardKey::PERIOD:
      return ".";
    case (uint32_t)KeyboardKey::SLASH:
      return "/";
    case (uint32_t)KeyboardKey::ZERO:
      return "0";
    case (uint32_t)KeyboardKey::ONE:
      return "1";
    case (uint32_t)KeyboardKey::TWO:
      return "2";
    case (uint32_t)KeyboardKey::THREE:
      return "3";
    case (uint32_t)KeyboardKey::FOUR:
      return "4";
    case (uint32_t)KeyboardKey::FIVE:
      return "5";
    case (uint32_t)KeyboardKey::SIX:
      return "6";
    case (uint32_t)KeyboardKey::SEVEN:
      return "7";
    case (uint32_t)KeyboardKey::EIGHT:
      return "8";
    case (uint32_t)KeyboardKey::NINE:
      return "9";
    case (uint32_t)KeyboardKey::SEMICOLON:
      return ";";
    case (uint32_t)KeyboardKey::EQUAL:
      return "=";
    case (uint32_t)KeyboardKey::A:
      return "A";
    case (uint32_t)KeyboardKey::B:
      return "B";
    case (uint32_t)KeyboardKey::C:
      return "C";
    case (uint32_t)KeyboardKey::D:
      return "D";
    case (uint32_t)KeyboardKey::E:
      return "E";
    case (uint32_t)KeyboardKey::F:
      return "F";
    case (uint32_t)KeyboardKey::G:
      return "G";
    case (uint32_t)KeyboardKey::H:
      return "H";
    case (uint32_t)KeyboardKey::I:
      return "I";
    case (uint32_t)KeyboardKey::J:
      return "J";
    case (uint32_t)KeyboardKey::K:
      return "K";
    case (uint32_t)KeyboardKey::L:
      return "L";
    case (uint32_t)KeyboardKey::M:
      return "M";
    case (uint32_t)KeyboardKey::N:
      return "N";
    case (uint32_t)KeyboardKey::O:
      return "O";
    case (uint32_t)KeyboardKey::P:
      return "P";
    case (uint32_t)KeyboardKey::Q:
      return "Q";
    case (uint32_t)KeyboardKey::R:
      return "R";
    case (uint32_t)KeyboardKey::S:
      return "S";
    case (uint32_t)KeyboardKey::T:
      return "T";
    case (uint32_t)KeyboardKey::U:
      return "U";
    case (uint32_t)KeyboardKey::V:
      return "V";
    case (uint32_t)KeyboardKey::W:
      return "W";
    case (uint32_t)KeyboardKey::X:
      return "X";
    case (uint32_t)KeyboardKey::Y:
      return "Y";
    case (uint32_t)KeyboardKey::Z:
      return "Z";
    case (uint32_t)KeyboardKey::LEFT_BRACKET:
      return "[";
    case (uint32_t)KeyboardKey::BACKSLASH:
      return "'\'";
    case (uint32_t)KeyboardKey::RIGHT_BRACKET:
      return "]";
    case (uint32_t)KeyboardKey::GRAVE:
      return "`";
    case (uint32_t)KeyboardKey::SPACE:
      return "Space";
    case (uint32_t)KeyboardKey::ESCAPE:
      return "Esc";
    case (uint32_t)KeyboardKey::ENTER:
      return "Enter";
    case (uint32_t)KeyboardKey::TAB:
      return "Tab";
    case (uint32_t)KeyboardKey::BACKSPACE:
      return "Backspace";
    case (uint32_t)KeyboardKey::INSERT:
      return "Ins";
    case (uint32_t)KeyboardKey::Delete:
      return "Del";
    case (uint32_t)KeyboardKey::RIGHT:
      return "Cursor right";
    case (uint32_t)KeyboardKey::LEFT:
      return "Cursor left";
    case (uint32_t)KeyboardKey::DOWN:
      return "Cursor down";
    case (uint32_t)KeyboardKey::UP:
      return "Cursor up";
    case (uint32_t)KeyboardKey::PAGE_UP:
      return "Page up";
    case (uint32_t)KeyboardKey::PAGE_DOWN:
      return "Page down";
    case (uint32_t)KeyboardKey::HOME:
      return "Home";
    case (uint32_t)KeyboardKey::END:
      return "End";
    case (uint32_t)KeyboardKey::CAPS_LOCK:
      return "Caps lock";
    case (uint32_t)KeyboardKey::SCROLL_LOCK:
      return "Scroll down";
    case (uint32_t)KeyboardKey::NUM_LOCK:
      return "Num lock";
    case (uint32_t)KeyboardKey::PRINT_SCREEN:
      return "Print screen";
    case (uint32_t)KeyboardKey::PAUSE:
      return "Pause";
    case (uint32_t)KeyboardKey::F1:
      return "F1";
    case (uint32_t)KeyboardKey::F2:
      return "F2";
    case (uint32_t)KeyboardKey::F3:
      return "F3";
    case (uint32_t)KeyboardKey::F4:
      return "F4";
    case (uint32_t)KeyboardKey::F5:
      return "F5";
    case (uint32_t)KeyboardKey::F6:
      return "F6";
    case (uint32_t)KeyboardKey::F7:
      return "F7";
    case (uint32_t)KeyboardKey::F8:
      return "F8";
    case (uint32_t)KeyboardKey::F9:
      return "F9";
    case (uint32_t)KeyboardKey::F10:
      return "F10";
    case (uint32_t)KeyboardKey::F11:
      return "F11";
    case (uint32_t)KeyboardKey::F12:
      return "F12";
    case (uint32_t)KeyboardKey::LEFT_SHIFT:
      return "Shift left";
    case (uint32_t)KeyboardKey::LEFT_CONTROL:
      return "Control left";
    case (uint32_t)KeyboardKey::LEFT_ALT:
      return "Alt left";
    case (uint32_t)KeyboardKey::LEFT_SUPER:
      return "Super left";
    case (uint32_t)KeyboardKey::RIGHT_SHIFT:
      return "Shift right";
    case (uint32_t)KeyboardKey::RIGHT_CONTROL:
      return "Control right";
    case (uint32_t)KeyboardKey::RIGHT_ALT:
      return "Alt right";
    case (uint32_t)KeyboardKey::RIGHT_SUPER:
      return "Super right";
    case (uint32_t)KeyboardKey::KB_MENU:
      return "KB menu";
    case (uint32_t)KeyboardKey::KP_0:
      return "Keypad 0";
    case (uint32_t)KeyboardKey::KP_1:
      return "Keypad 1";
    case (uint32_t)KeyboardKey::KP_2:
      return "Keypad 2";
    case (uint32_t)KeyboardKey::KP_3:
      return "Keypad 3";
    case (uint32_t)KeyboardKey::KP_4:
      return "Keypad 4";
    case (uint32_t)KeyboardKey::KP_5:
      return "Keypad 5";
    case (uint32_t)KeyboardKey::KP_6:
      return "Keypad 6";
    case (uint32_t)KeyboardKey::KP_7:
      return "Keypad 7";
    case (uint32_t)KeyboardKey::KP_8:
      return "Keypad 8";
    case (uint32_t)KeyboardKey::KP_9:
      return "Keypad 9";
    case (uint32_t)KeyboardKey::KP_DECIMAL:
      return "Keypad .";
    case (uint32_t)KeyboardKey::KP_DIVIDE:
      return "Keypad /";
    case (uint32_t)KeyboardKey::KP_MULTIPLY:
      return "Keypad *";
    case (uint32_t)KeyboardKey::KP_SUBTRACT:
      return "Keypad -";
    case (uint32_t)KeyboardKey::KP_ADD:
      return "Keypad +";
    case (uint32_t)KeyboardKey::KP_ENTER:
      return "Keypad Enter";
    case (uint32_t)KeyboardKey::KP_EQUAL:
      return "Keypad =";
    default:
      return "";
    };
  };

  /*
   * Execute the given function within corresponding to the window's lifetime.
   * On desktop platforms this is just a wrapper around
   * while(!win->should_close()) { ... } and it's most likely not what you want
   * due to it being more inconvienent to use. However, if you are making
   * something for the web, it is required, because Javascript/WASM does not
   * like doing the former.
   * Because of the latter requirement, this cannot
   * actually take a C++ function, it has to be a C style function pointer,
   * hence why you should avoid this unless you absolutely need it.
   */
  virtual void loop(void (*func)())
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
      = 0;
#else
  {
    while (!this->should_close()) {
      func();
    }
  }
#endif
};

class WindowBuilder {
private:
  WindowFlags mFlags;
  int mWidth = 1024;
  int mHeight = 768;

public:
  IOILIB_EXPORT static WindowBuilder init();

#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &vsync_hint(); // try enabling V-Sync on GPU
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &fullscreen_mode(); // run program in fullscreen
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &resizable(); // allow resizable window
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &undecorated(); // disable window decoration
                                              // (frame and buttons)
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &hidden(); // hide window
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &minimized(); // minimize window (iconify)
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &
  maximized(); // maximize window (expanded to monitor)
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &unfocused(); // window non focused
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &topmost(); // window always on top
#if defined(IOILIB_WEB) && !defined(IOILIB_NO_WEB_WARNINGS)
  [[deprecated("On web platforms, Window flags do not apply. Mute this warning "
               "with IOILIB_NO_WEB_WARNINGS")]]
#endif
  IOILIB_EXPORT WindowBuilder &transparent(); // transparent framebuffer

  IOILIB_EXPORT WindowBuilder &width(int width);
  IOILIB_EXPORT WindowBuilder &height(int height);
  IOILIB_EXPORT Window *build(std::string title);
};
