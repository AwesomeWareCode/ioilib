#pragma once

// gamepad button
#include "types.hpp"
#include <cstdint>
#include <string>

enum class GamepadButton : uint8_t {
  South = 1,
  East = 2,
  C = 3,
  North = 4,
  West = 5,
  Z = 6,
  LeftTrigger = 7,
  RightTrigger = 8,
  LeftTrigger2 = 9,
  RightTrigger2 = 10,
  Select = 11,
  Start = 12,
  Mode = 13,
  LeftThumb = 14,
  RightThumb = 15,
  DPadUp = 16,
  DPadDown = 17,
  DPadLeft = 18,
  DPadRight = 19,
};

// gamepad axis
enum class GamepadAxis : uint8_t {
  LeftStickX = 1,
  LeftStickY = 2,
  LeftZ = 3,
  RightStickX = 4,
  RightStickY = 5,
  RightZ = 6,
  DPadX = 7,
  DPadY = 8,
};

// gamepad
class Gamepad {
  struct gilrs_state *mGilrsState;
  struct gamepad_inner *mPrivate;

  friend class Window;

public:
  IOILIB_EXPORT ~Gamepad();

  /// Checks if a gamepad is connected
  IOILIB_EXPORT bool is_connected();
  /// Gets the name of this gamepad.
  IOILIB_EXPORT std::string name();
  /// Check if this gamepad button is pressed
  IOILIB_EXPORT bool is_button_pressed(GamepadButton button);
  /// Check if this gamepad button is held down
  IOILIB_EXPORT bool is_button_down(GamepadButton button);
  /// Check if this gamepad button is released
  IOILIB_EXPORT bool is_button_released(GamepadButton button);
  /// Get the movement of this axis
  IOILIB_EXPORT float axis_movement(GamepadAxis axis);
  /// Vibrate the gamepad
  IOILIB_EXPORT void set_vibration(float weak, float strong, uint32_t ms);
};
