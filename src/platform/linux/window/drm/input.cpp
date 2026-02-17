#include "../xkb.h"
#include "window.hpp"
#include <cstdint>
#include <sys/cdefs.h>
#include <xkbcommon/xkbcommon.h>

extern "C" {
void drm_libinput_key_to_cpp(DRMWindow *win, uint32_t key, uint32_t state) {
  if (!has_xkb()) {
    return;
  }
  if (!win->mXKBKeymap) {
    return;
  }
  char buf[128];

  uint32_t keycode = key + 8;

  auto layout = xkb_state_key_get_layout(win->mXKBState, keycode);
  auto level_num =
      xkb_keymap_num_levels_for_key(win->mXKBKeymap, keycode, layout) - 1;
  for (int level = 0; level <= level_num; level++) {
    const xkb_keysym_t *syms_out;
    int sym_num = xkb_keymap_key_get_syms_by_level(win->mXKBKeymap, keycode,
                                                   layout, level, &syms_out);
    if (syms_out == NULL) {
      return;
    }
    for (int sym_idx = 0; sym_idx < sym_num; sym_idx++) {
      if (state) {
        win->keyStateMap.insert_or_assign(syms_out[sym_idx],
                                          BITWISE_BUTTON_RELEASED);
      } else {
        win->keyStateMap.insert_or_assign(
            syms_out[sym_idx], BITWISE_BUTTON_DOWN | BITWISE_BUTTON_PRESSED);
      }
    }
  }
};
void drm_libinput_mouse_click_to_cpp(DRMWindow *win, uint32_t button,
                                     uint32_t state) {
  if (state == 0) {
    win->mouseButtonMap[(uint8_t)button] |= BITWISE_BUTTON_PRESSED;
    win->mouseButtonMap[(uint8_t)button] |= BITWISE_BUTTON_DOWN;
  }
  if (state == 1) {
    win->mouseButtonMap[(uint8_t)button] = BITWISE_BUTTON_RELEASED;
  }
}
}
