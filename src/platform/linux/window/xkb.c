#include <assert.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define SKIP_DEFINES
#include "xkb.h"

xkb_func_table xkb_funcs;
static void *xkb_library = NULL;
static bool _has_xkb = false;

#ifdef __cplusplus
extern "C" {
#endif

void xkb_library_setup() {
  if (xkb_library != NULL) {
    return;
  }
  xkb_library = dlopen("libxkbcommon.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!xkb_library) {
    printf("libxkbcommon.so not found.");
    return;
  }

  bool libloading_debug = getenv("DEBUG_LIBLOADING") != NULL;

#define LIBLOAD(x)                                                             \
  do {                                                                         \
    if (libloading_debug) {                                                    \
      printf(#x "...");                                                        \
    }                                                                          \
    xkb_funcs.x = dlsym(xkb_library, #x);                                      \
    if (libloading_debug) {                                                    \
      if (!xkb_funcs.x) {                                                      \
        printf("not found. marking xkb as NOT found!\n");                      \
        return;                                                                \
      } else {                                                                 \
        printf("found\n");                                                     \
      }                                                                        \
    };                                                                         \
  } while (0)

  LIBLOAD(xkb_context_new);
  LIBLOAD(xkb_keymap_key_get_syms_by_level);
  LIBLOAD(xkb_keysym_get_name);
  LIBLOAD(xkb_keymap_unref);
  LIBLOAD(xkb_state_unref);
  LIBLOAD(xkb_state_key_get_one_sym);
  LIBLOAD(xkb_state_new);
  LIBLOAD(xkb_state_key_get_layout);
  LIBLOAD(xkb_keymap_new_from_string);
  LIBLOAD(xkb_keymap_num_levels_for_key);
  LIBLOAD(xkb_state_key_get_utf8);
  LIBLOAD(xkb_keymap_new_from_names);

  _has_xkb = true;
}

bool has_xkb() { return _has_xkb; }

#ifdef __cplusplus
}
#endif
