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
  };

  virtual ~Window() {};

  /// Grab the renderer that the Window will use, using the nth gpu.
  virtual Renderer *get_renderer(size_t gpu_idx) = 0;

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
// We pretty much only support Clang for PC platforms.
// If you're here because you're targetting a console or obscure platform,
// just conditionally compile this out, it's not worth it.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc99-designator"
    static const char *keyTransMap[] = {
        [(uint32_t)KeyboardKey::Null] = "NULL",
        [(uint32_t)KeyboardKey::APOSTROPHE] = "'",
        [(uint32_t)KeyboardKey::COMMA] = ",",
        [(uint32_t)KeyboardKey::MINUS] = "-",
        [(uint32_t)KeyboardKey::PERIOD] = ".",
        [(uint32_t)KeyboardKey::SLASH] = "/",
        [(uint32_t)KeyboardKey::ZERO] = "0",
        [(uint32_t)KeyboardKey::ONE] = "1",
        [(uint32_t)KeyboardKey::TWO] = "2",
        [(uint32_t)KeyboardKey::THREE] = "3",
        [(uint32_t)KeyboardKey::FOUR] = "4",
        [(uint32_t)KeyboardKey::FIVE] = "5",
        [(uint32_t)KeyboardKey::SIX] = "6",
        [(uint32_t)KeyboardKey::SEVEN] = "7",
        [(uint32_t)KeyboardKey::EIGHT] = "8",
        [(uint32_t)KeyboardKey::NINE] = "9",
        [(uint32_t)KeyboardKey::SEMICOLON] = ";",
        [(uint32_t)KeyboardKey::EQUAL] = "=",
        [(uint32_t)KeyboardKey::A] = "A",
        [(uint32_t)KeyboardKey::B] = "B",
        [(uint32_t)KeyboardKey::C] = "C",
        [(uint32_t)KeyboardKey::D] = "D",
        [(uint32_t)KeyboardKey::E] = "E",
        [(uint32_t)KeyboardKey::F] = "F",
        [(uint32_t)KeyboardKey::G] = "G",
        [(uint32_t)KeyboardKey::H] = "H",
        [(uint32_t)KeyboardKey::I] = "I",
        [(uint32_t)KeyboardKey::J] = "J",
        [(uint32_t)KeyboardKey::K] = "K",
        [(uint32_t)KeyboardKey::L] = "L",
        [(uint32_t)KeyboardKey::M] = "M",
        [(uint32_t)KeyboardKey::N] = "N",
        [(uint32_t)KeyboardKey::O] = "O",
        [(uint32_t)KeyboardKey::P] = "P",
        [(uint32_t)KeyboardKey::Q] = "Q",
        [(uint32_t)KeyboardKey::R] = "R",
        [(uint32_t)KeyboardKey::S] = "S",
        [(uint32_t)KeyboardKey::T] = "T",
        [(uint32_t)KeyboardKey::U] = "U",
        [(uint32_t)KeyboardKey::V] = "V",
        [(uint32_t)KeyboardKey::W] = "W",
        [(uint32_t)KeyboardKey::X] = "X",
        [(uint32_t)KeyboardKey::Y] = "Y",
        [(uint32_t)KeyboardKey::Z] = "Z",
        [(uint32_t)KeyboardKey::LEFT_BRACKET] = "[",
        [(uint32_t)KeyboardKey::BACKSLASH] = "'\'",
        [(uint32_t)KeyboardKey::RIGHT_BRACKET] = "]",
        [(uint32_t)KeyboardKey::GRAVE] = "`",
        [(uint32_t)KeyboardKey::SPACE] = "Space",
        [(uint32_t)KeyboardKey::ESCAPE] = "Esc",
        [(uint32_t)KeyboardKey::ENTER] = "Enter",
        [(uint32_t)KeyboardKey::TAB] = "Tab",
        [(uint32_t)KeyboardKey::BACKSPACE] = "Backspace",
        [(uint32_t)KeyboardKey::INSERT] = "Ins",
        [(uint32_t)KeyboardKey::Delete] = "Del",
        [(uint32_t)KeyboardKey::RIGHT] = "Cursor right",
        [(uint32_t)KeyboardKey::LEFT] = "Cursor left",
        [(uint32_t)KeyboardKey::DOWN] = "Cursor down",
        [(uint32_t)KeyboardKey::UP] = "Cursor up",
        [(uint32_t)KeyboardKey::PAGE_UP] = "Page up",
        [(uint32_t)KeyboardKey::PAGE_DOWN] = "Page down",
        [(uint32_t)KeyboardKey::HOME] = "Home",
        [(uint32_t)KeyboardKey::END] = "End",
        [(uint32_t)KeyboardKey::CAPS_LOCK] = "Caps lock",
        [(uint32_t)KeyboardKey::SCROLL_LOCK] = "Scroll down",
        [(uint32_t)KeyboardKey::NUM_LOCK] = "Num lock",
        [(uint32_t)KeyboardKey::PRINT_SCREEN] = "Print screen",
        [(uint32_t)KeyboardKey::PAUSE] = "Pause",
        [(uint32_t)KeyboardKey::F1] = "F1",
        [(uint32_t)KeyboardKey::F2] = "F2",
        [(uint32_t)KeyboardKey::F3] = "F3",
        [(uint32_t)KeyboardKey::F4] = "F4",
        [(uint32_t)KeyboardKey::F5] = "F5",
        [(uint32_t)KeyboardKey::F6] = "F6",
        [(uint32_t)KeyboardKey::F7] = "F7",
        [(uint32_t)KeyboardKey::F8] = "F8",
        [(uint32_t)KeyboardKey::F9] = "F9",
        [(uint32_t)KeyboardKey::F10] = "F10",
        [(uint32_t)KeyboardKey::F11] = "F11",
        [(uint32_t)KeyboardKey::F12] = "F12",
        [(uint32_t)KeyboardKey::LEFT_SHIFT] = "Shift left",
        [(uint32_t)KeyboardKey::LEFT_CONTROL] = "Control left",
        [(uint32_t)KeyboardKey::LEFT_ALT] = "Alt left",
        [(uint32_t)KeyboardKey::LEFT_SUPER] = "Super left",
        [(uint32_t)KeyboardKey::RIGHT_SHIFT] = "Shift right",
        [(uint32_t)KeyboardKey::RIGHT_CONTROL] = "Control right",
        [(uint32_t)KeyboardKey::RIGHT_ALT] = "Alt right",
        [(uint32_t)KeyboardKey::RIGHT_SUPER] = "Super right",
        [(uint32_t)KeyboardKey::KB_MENU] = "KB menu",
        [(uint32_t)KeyboardKey::KP_0] = "Keypad 0",
        [(uint32_t)KeyboardKey::KP_1] = "Keypad 1",
        [(uint32_t)KeyboardKey::KP_2] = "Keypad 2",
        [(uint32_t)KeyboardKey::KP_3] = "Keypad 3",
        [(uint32_t)KeyboardKey::KP_4] = "Keypad 4",
        [(uint32_t)KeyboardKey::KP_5] = "Keypad 5",
        [(uint32_t)KeyboardKey::KP_6] = "Keypad 6",
        [(uint32_t)KeyboardKey::KP_7] = "Keypad 7",
        [(uint32_t)KeyboardKey::KP_8] = "Keypad 8",
        [(uint32_t)KeyboardKey::KP_9] = "Keypad 9",
        [(uint32_t)KeyboardKey::KP_DECIMAL] = "Keypad .",
        [(uint32_t)KeyboardKey::KP_DIVIDE] = "Keypad /",
        [(uint32_t)KeyboardKey::KP_MULTIPLY] = "Keypad *",
        [(uint32_t)KeyboardKey::KP_SUBTRACT] = "Keypad -",
        [(uint32_t)KeyboardKey::KP_ADD] = "Keypad +",
        [(uint32_t)KeyboardKey::KP_ENTER] = "Keypad Enter",
        [(uint32_t)KeyboardKey::KP_EQUAL] = "Keypad ="};
#pragma clang diagnostic pop
    return keyTransMap[(uint32_t)key];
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
  virtual void loop(void (*func)()) {
    while (!this->should_close()) {
      func();
    }
  }
};

class WindowBuilder {
private:
  WindowFlags mFlags;
  int mWidth = 1024;
  int mHeight = 768;

public:
  IOILIB_EXPORT static WindowBuilder init();

  IOILIB_EXPORT WindowBuilder &vsync_hint();      // try enabling V-Sync on GPU
  IOILIB_EXPORT WindowBuilder &fullscreen_mode(); // run program in fullscreen
  IOILIB_EXPORT WindowBuilder &resizable();       // allow resizable window
  IOILIB_EXPORT WindowBuilder &undecorated();     // disable window decoration
                                                  // (frame and buttons)
  IOILIB_EXPORT WindowBuilder &hidden();          // hide window
  IOILIB_EXPORT WindowBuilder &minimized();       // minimize window (iconify)
  IOILIB_EXPORT WindowBuilder &
  maximized(); // maximize window (expanded to monitor)
  IOILIB_EXPORT WindowBuilder &unfocused(); // window non focused
  IOILIB_EXPORT WindowBuilder &topmost();   // window always on top

  IOILIB_EXPORT WindowBuilder &width(int width);
  IOILIB_EXPORT WindowBuilder &height(int height);
  IOILIB_EXPORT Window *build(std::string title);
};
