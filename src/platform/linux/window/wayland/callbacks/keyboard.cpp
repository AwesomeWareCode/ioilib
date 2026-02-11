#include "../../xkb.h"
#include "../window.hpp"
#include <cstddef>
#include <cstdint>
#include <ioilib/utils/print.hpp>
#include <sys/mman.h>
#include <xkbcommon/xkbcommon.h>

void WaylandWindow::keyboard_handle_enter(void *data,
                                          struct wl_keyboard *keyboard,
                                          uint32_t serial,
                                          struct wl_surface *surface,
                                          struct wl_array *keys) {
  WaylandWindow *self = (WaylandWindow *)data;

  if (!has_xkb()) {
    return;
  }

  uint32_t *key;
  wl_array_for_each(key, keys) {
    char buf[128];
    xkb_keysym_t sym = xkb_state_key_get_one_sym(self->mXKBState, *key + 8);
    xkb_keysym_get_name(sym, buf, sizeof(buf));
    xkb_state_key_get_utf8(self->mXKBState, *key + 8, buf, sizeof(buf));
  }
}

void WaylandWindow::keyboard_handle_leave(void *data,
                                          struct wl_keyboard *keyboard,
                                          uint32_t serial,
                                          struct wl_surface *surface) {}

void WaylandWindow::keyboard_handle_key(void *data,
                                        struct wl_keyboard *keyboard,
                                        uint32_t serial, uint32_t time,
                                        uint32_t key, uint32_t state) {
  WaylandWindow *self = (WaylandWindow *)data;
  if (!has_xkb()) {
    return;
  }
  if (!self->mXKBKeymap) {
    return;
  }
  char buf[128];

  uint32_t keycode = key + 8;
  // xkb_keysym_t sym = xkb_state_key_get_one_sym(self->mXKBState, keycode);
  // xkb_keysym_get_name(sym, buf, sizeof(buf));

  auto layout = xkb_state_key_get_layout(self->mXKBState, keycode);
  auto level_num =
      xkb_keymap_num_levels_for_key(self->mXKBKeymap, keycode, layout) - 1;
  for (int level = 0; level <= level_num; level++) {
    const xkb_keysym_t *syms_out;
    int sym_num = xkb_keymap_key_get_syms_by_level(self->mXKBKeymap, keycode,
                                                   layout, level, &syms_out);
    if (syms_out == NULL) {
      return;
    }
    for (int sym_idx = 0; sym_idx < sym_num; sym_idx++) {
      if (state == WL_KEYBOARD_KEY_STATE_PRESSED) {
        self->keyStateMap.insert_or_assign(
            syms_out[sym_idx], BITWISE_BUTTON_DOWN | BITWISE_BUTTON_PRESSED);
      } else {
        self->keyStateMap.insert_or_assign(syms_out[sym_idx],
                                           BITWISE_BUTTON_RELEASED);
      }
    }
  }
};

void WaylandWindow::keyboard_handle_modifiers(
    void *data, struct wl_keyboard *keyboard, uint32_t serial,
    uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked,
    uint32_t group) {}
void WaylandWindow::keyboard_handle_repeat_info(void *data,
                                                struct wl_keyboard *keyboard,
                                                int rate, int delay) {}

void WaylandWindow::keyboard_handle_keymap(void *data,
                                           struct wl_keyboard *keyboard,
                                           uint32_t format, int fd,
                                           uint32_t size) {
  WaylandWindow *self = (WaylandWindow *)data;
  if (!has_xkb()) {
    return;
  }
  assert(format == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1);
  char *map_shm = (char *)mmap(NULL, size, PROT_READ, MAP_SHARED, fd, 0);
  assert(map_shm != MAP_FAILED);
  struct xkb_keymap *xkb_keymap = xkb_keymap_new_from_string(
      self->mXKBContext, map_shm, XKB_KEYMAP_FORMAT_TEXT_V1,
      XKB_KEYMAP_COMPILE_NO_FLAGS);
  munmap(map_shm, size);
  close(fd);
  struct xkb_state *xkb_state = xkb_state_new(xkb_keymap);
  xkb_keymap_unref(self->mXKBKeymap);
  xkb_state_unref(self->mXKBState);
  self->mXKBKeymap = xkb_keymap;
  self->mXKBState = xkb_state;
}
