#include "../utils/ioilib_rust.h"
#include <ioilib/utils/print.hpp>
#include <ioilib/window.hpp>

#ifdef __linux__
#include <dlfcn.h>
#endif

#ifndef IOILIB_WEB
extern "C" {
struct gilrs_state *gilrs_internal_setup();
#define gilrs_free(g) ioilib_rust_type_free(g);
void gilrs_state_update(struct gilrs_state *);

struct gamepad_inner **gilrs_get_gamepads(struct gilrs_state *, size_t *);
bool gilrs_gamepad_is_connected(struct gamepad_inner *inner);
void gilrs_gamepad_name(struct gamepad_inner *inner, char *out, size_t len);
bool gilrs_gamepad_is_button_pressed(struct gilrs_state *,
                                     struct gamepad_inner *inner,
                                     GamepadButton button);
bool gilrs_gamepad_is_button_down(struct gilrs_state *,
                                  struct gamepad_inner *inner,
                                  GamepadButton button);
bool gilrs_gamepad_is_button_released(struct gilrs_state *,
                                      struct gamepad_inner *inner,
                                      GamepadButton button);
float gilrs_gamepad_axis_movement(struct gilrs_state *,
                                  struct gamepad_inner *inner,
                                  GamepadAxis axis);
void gilrs_gamepad_set_vibration(struct gilrs_state *,
                                 struct gamepad_inner *inner, float weak,
                                 float strong, uint32_t ms);
}
#endif

void Window::internal_gamepad_setup() {
#ifndef IOILIB_WEB
#ifdef __linux__
  /* If libudev.so is not present at runtime, bail and don't allow gamepads to
   * be used. */
  void *lib = dlopen("libudev.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!lib) {
    println("libudev.so not found, there will be no gamepad support");
    mGamepadsSupported = false;
    return;
  }

  dlclose(lib);
#endif

  mGamepadState = gilrs_internal_setup();
#else
  mGamepadState = NULL;
#endif
}

void Window::gamepad_state_update() {
#ifndef IOILIB_WEB
  if (mGamepadsSupported) {
    gilrs_state_update(mGamepadState);
  }
#endif
}

std::vector<Gamepad *> Window::gamepads() {
  std::vector<Gamepad *> gamepads;
#ifndef IOILIB_WEB
  if (!mGamepadsSupported) {
    return std::vector<Gamepad *>();
  }
  size_t len;
  auto raw_gamepads = gilrs_get_gamepads(mGamepadState, &len);
  if (raw_gamepads == nullptr) {
    return std::vector<Gamepad *>();
  }
  for (int i = 0; i < len; i++) {
    Gamepad *g = new Gamepad();
    g->mPrivate = raw_gamepads[i];
    g->mGilrsState = this->mGamepadState;
    gamepads.push_back(g);
  }
  gilrs_free(raw_gamepads);
#endif
  return gamepads;
}

bool Gamepad::is_connected() {
#ifndef IOILIB_WEB
  return gilrs_gamepad_is_connected(mPrivate);
#else
  return false;
#endif
};
std::string Gamepad::name() {
  char st[255];

#ifndef IOILIB_WEB
  gilrs_gamepad_name(mPrivate, st, 255);
#endif

  return st;
};
bool Gamepad::is_button_pressed(GamepadButton button) {
#ifndef IOILIB_WEB
  return gilrs_gamepad_is_button_pressed(mGilrsState, mPrivate, button);
#else
  return false;
#endif
};
bool Gamepad::is_button_down(GamepadButton button) {
#ifndef IOILIB_WEB
  return gilrs_gamepad_is_button_down(mGilrsState, mPrivate, button);
#else
  return false;
#endif
};
bool Gamepad::is_button_released(GamepadButton button) {
#ifndef IOILIB_WEB
  return gilrs_gamepad_is_button_released(mGilrsState, mPrivate, button);
#else
  return false;
#endif
};
float Gamepad::axis_movement(GamepadAxis axis) {
#ifndef IOILIB_WEB
  return gilrs_gamepad_axis_movement(mGilrsState, mPrivate, axis);
#else
  return 0.0;
#endif
};
void Gamepad::set_vibration(float weak, float strong, uint32_t ms) {
#ifndef IOILIB_WEB
  return gilrs_gamepad_set_vibration(mGilrsState, mPrivate, weak, strong, ms);
#endif
};

Gamepad::~Gamepad() {
  if (mPrivate)
    gilrs_free(mPrivate);
}
