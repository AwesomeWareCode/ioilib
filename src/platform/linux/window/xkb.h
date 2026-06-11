#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <xkbcommon/xkbcommon.h>

void xkb_library_setup();
bool has_xkb();

typedef struct xkb_func_table_t {
  struct xkb_context *(*xkb_context_new)(enum xkb_context_flags flags);
  int (*xkb_keymap_key_get_syms_by_level)(struct xkb_keymap *keymap,
                                          xkb_keycode_t key,
                                          xkb_layout_index_t layout,
                                          xkb_level_index_t level,
                                          const xkb_keysym_t **syms_out);
  int (*xkb_keysym_get_name)(xkb_keysym_t keysym, char *buffer, size_t size);
  void (*xkb_keymap_unref)(struct xkb_keymap *keymap);
  void (*xkb_state_unref)(struct xkb_state *state);
  xkb_keysym_t (*xkb_state_key_get_one_sym)(struct xkb_state *state,
                                            xkb_keycode_t key);
  struct xkb_state *(*xkb_state_new)(struct xkb_keymap *keymap);
  xkb_layout_index_t (*xkb_state_key_get_layout)(struct xkb_state *state,
                                                 xkb_keycode_t key);
  struct xkb_keymap *(*xkb_keymap_new_from_string)(
      struct xkb_context *context, const char *string,
      enum xkb_keymap_format format, enum xkb_keymap_compile_flags flags);
  xkb_level_index_t (*xkb_keymap_num_levels_for_key)(struct xkb_keymap *keymap,
                                                     xkb_keycode_t key,
                                                     xkb_layout_index_t layout);
  int (*xkb_state_key_get_utf8)(struct xkb_state *state, xkb_keycode_t key,
                                char *buffer, size_t size);
  struct xkb_keymap *(*xkb_keymap_new_from_names)(
      struct xkb_context *context, const struct xkb_rule_names *names,
      enum xkb_keymap_compile_flags flags);

} xkb_func_table;

extern xkb_func_table xkb_funcs;

#ifndef SKIP_DEFINES
#define xkb_context_new xkb_funcs.xkb_context_new
#define xkb_keymap_key_get_syms_by_level                                       \
  xkb_funcs.xkb_keymap_key_get_syms_by_level
#define xkb_keysym_get_name xkb_funcs.xkb_keysym_get_name
#define xkb_keymap_unref xkb_funcs.xkb_keymap_unref
#define xkb_state_unref xkb_funcs.xkb_state_unref
#define xkb_state_key_get_one_sym xkb_funcs.xkb_state_key_get_one_sym
#define xkb_state_new xkb_funcs.xkb_state_new
#define xkb_state_key_get_layout xkb_funcs.xkb_state_key_get_layout
#define xkb_keymap_new_from_string xkb_funcs.xkb_keymap_new_from_string
#define xkb_keymap_num_levels_for_key xkb_funcs.xkb_keymap_num_levels_for_key
#define xkb_state_key_get_utf8 xkb_funcs.xkb_state_key_get_utf8
#define xkb_keymap_new_from_names xkb_funcs.xkb_keymap_new_from_names
#endif

#ifdef __cplusplus
}
#endif
