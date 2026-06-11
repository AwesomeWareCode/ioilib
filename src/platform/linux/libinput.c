// on debug builds we just link to libinput
#ifndef IOILIB_DEBUG
#include <assert.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct libinput_event;
struct libinput_interface;
struct libinput_event_tablet_tool;
struct udev;
enum libinput_event_type {
  EVENT_TYPE_DUMMY = 0,
};
enum libinput_key_state {
  KEY_STATE_DUMMY = 0,
};

static struct libinput_table_t {
  void (*_libinput_event_destroy)(struct libinput_event *event);
  enum libinput_event_type (*_libinput_event_get_type)(
      struct libinput_event *event);
  struct libinput_event_pointer *(*_libinput_event_get_pointer_event)(
      struct libinput_event *event);
  struct libinput_event_keyboard *(*_libinput_event_get_keyboard_event)(
      struct libinput_event *event);
  struct libinput_event_touch *(*_libinput_event_get_touch_event)(
      struct libinput_event *event);
  struct libinput_event_gesture *(*_libinput_event_get_gesture_event)(
      struct libinput_event *event);
  struct libinput_event_tablet_tool *(*_libinput_event_get_tablet_tool_event)(
      struct libinput_event *event);
  struct libinput_event_tablet_pad *(*_libinput_event_get_tablet_pad_event)(
      struct libinput_event *event);
  struct libinput_event_switch *(*_libinput_event_get_switch_event)(
      struct libinput_event *event);
  struct libinput_event_device_notify *(
      *_libinput_event_get_device_notify_event)(struct libinput_event *event);
  struct libinput_event *(*_libinput_event_device_notify_get_base_event)(
      struct libinput_event_device_notify *event);
  uint32_t (*_libinput_event_keyboard_get_key)(
      struct libinput_event_keyboard *event);
  enum libinput_key_state (*_libinput_event_keyboard_get_key_state)(
      struct libinput_event_keyboard *event);
  struct libinput_event *(*_libinput_event_keyboard_get_base_event)(
      struct libinput_event_keyboard *event);
  struct libinput_event *(*_libinput_event_pointer_get_base_event)(
      struct libinput_event_pointer *event);
  struct libinput_event *(*_libinput_event_touch_get_base_event)(
      struct libinput_event_touch *event);
  struct libinput_event *(*_libinput_event_gesture_get_base_event)(
      struct libinput_event_gesture *event);
  struct libinput_event *(*_libinput_event_tablet_tool_get_base_event)(
      struct libinput_event_tablet_tool *event);
  struct libinput_event *(*_libinput_event_tablet_pad_get_base_event)(
      struct libinput_event_tablet_pad *event);
  struct libinput_event *(*_libinput_event_switch_get_base_event)(
      struct libinput_event_switch *event);
  struct libinput *(*_libinput_udev_create_context)(
      const struct libinput_interface *interface, void *user_data,
      struct udev *udev);
  int (*_libinput_udev_assign_seat)(struct libinput *libinput,
                                    const char *seat_id);
  int (*_libinput_dispatch)(struct libinput *libinput);
  struct libinput_event *(*_libinput_get_event)(struct libinput *libinput);
  struct libinput *(*_libinput_ref)(struct libinput *libinput);
  struct libinput *(*_libinput_unref)(struct libinput *libinput);
} libinput_table;

void *libinput_library = NULL;

bool populate_libinput_table() {
  libinput_library = dlopen("libinput.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!libinput_library) {
    return false;
  }

  bool libloading_debug = getenv("DEBUG_LIBLOADING") != NULL;

#define LIBLOAD(x)                                                             \
  do {                                                                         \
    if (libloading_debug) {                                                    \
      printf(#x "...");                                                        \
    }                                                                          \
    libinput_table._##x = dlsym(libinput_library, #x);                         \
                                                                               \
    if (libloading_debug) {                                                    \
      if (!libinput_table._##x) {                                              \
        printf("not found\n");                                                 \
      } else {                                                                 \
        printf("found\n");                                                     \
      }                                                                        \
    };                                                                         \
    if (!libinput_table._##x) {                                                \
      return false;                                                            \
    }                                                                          \
  } while (0)

  LIBLOAD(libinput_event_destroy);
  LIBLOAD(libinput_event_get_type);
  LIBLOAD(libinput_event_get_pointer_event);
  LIBLOAD(libinput_event_get_keyboard_event);
  LIBLOAD(libinput_event_get_touch_event);
  LIBLOAD(libinput_event_get_gesture_event);
  LIBLOAD(libinput_event_get_tablet_tool_event);
  LIBLOAD(libinput_event_get_tablet_pad_event);
  LIBLOAD(libinput_event_get_switch_event);
  LIBLOAD(libinput_event_get_device_notify_event);
  LIBLOAD(libinput_event_device_notify_get_base_event);
  LIBLOAD(libinput_event_keyboard_get_key);
  LIBLOAD(libinput_event_keyboard_get_key_state);
  LIBLOAD(libinput_event_keyboard_get_base_event);
  LIBLOAD(libinput_event_pointer_get_base_event);
  LIBLOAD(libinput_event_touch_get_base_event);
  LIBLOAD(libinput_event_gesture_get_base_event);
  LIBLOAD(libinput_event_tablet_tool_get_base_event);
  LIBLOAD(libinput_event_tablet_pad_get_base_event);
  LIBLOAD(libinput_event_switch_get_base_event);
  LIBLOAD(libinput_udev_create_context);
  LIBLOAD(libinput_udev_assign_seat);
  LIBLOAD(libinput_dispatch);
  LIBLOAD(libinput_get_event);
  LIBLOAD(libinput_ref);
  LIBLOAD(libinput_unref);

  return true;
};

void libinput_event_destroy(struct libinput_event *event) {
  libinput_table._libinput_event_destroy(event);
};

enum libinput_event_type libinput_event_get_type(struct libinput_event *event) {
  return libinput_table._libinput_event_get_type(event);
};
struct libinput_event_pointer *
libinput_event_get_pointer_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_pointer_event(event);
};
struct libinput_event_keyboard *
libinput_event_get_keyboard_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_keyboard_event(event);
};
struct libinput_event_touch *
libinput_event_get_touch_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_touch_event(event);
};
struct libinput_event_gesture *
libinput_event_get_gesture_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_gesture_event(event);
};
struct libinput_event_tablet_tool *
libinput_event_get_tablet_tool_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_tablet_tool_event(event);
};
struct libinput_event_tablet_pad *
libinput_event_get_tablet_pad_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_tablet_pad_event(event);
};
struct libinput_event_switch *
libinput_event_get_switch_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_switch_event(event);
};
struct libinput_event_device_notify *
libinput_event_get_device_notify_event(struct libinput_event *event) {
  return libinput_table._libinput_event_get_device_notify_event(event);
};
struct libinput_event *libinput_event_device_notify_get_base_event(
    struct libinput_event_device_notify *event) {
  return libinput_table._libinput_event_device_notify_get_base_event(event);
};
uint32_t
libinput_event_keyboard_get_key(struct libinput_event_keyboard *event) {
  return libinput_table._libinput_event_keyboard_get_key(event);
};
enum libinput_key_state
libinput_event_keyboard_get_key_state(struct libinput_event_keyboard *event) {
  return libinput_table._libinput_event_keyboard_get_key_state(event);
};
struct libinput_event *
libinput_event_keyboard_get_base_event(struct libinput_event_keyboard *event) {
  return libinput_table._libinput_event_keyboard_get_base_event(event);
};
struct libinput_event *
libinput_event_pointer_get_base_event(struct libinput_event_pointer *event) {
  return libinput_table._libinput_event_pointer_get_base_event(event);
};
struct libinput_event *
libinput_event_touch_get_base_event(struct libinput_event_touch *event) {
  return libinput_table._libinput_event_touch_get_base_event(event);
};
struct libinput_event *
libinput_event_gesture_get_base_event(struct libinput_event_gesture *event) {
  return libinput_table._libinput_event_gesture_get_base_event(event);
};
struct libinput_event *libinput_event_tablet_tool_get_base_event(
    struct libinput_event_tablet_tool *event) {
  return libinput_table._libinput_event_tablet_tool_get_base_event(event);
};
struct libinput_event *libinput_event_tablet_pad_get_base_event(
    struct libinput_event_tablet_pad *event) {
  return libinput_table._libinput_event_tablet_pad_get_base_event(event);
};
struct libinput_event *
libinput_event_switch_get_base_event(struct libinput_event_switch *event) {
  return libinput_table._libinput_event_switch_get_base_event(event);
};
struct libinput *
libinput_udev_create_context(const struct libinput_interface *interface,
                             void *user_data, struct udev *udev) {
  return libinput_table._libinput_udev_create_context(interface, user_data,
                                                      udev);
};
int libinput_udev_assign_seat(struct libinput *libinput, const char *seat_id) {
  return libinput_table._libinput_udev_assign_seat(libinput, seat_id);
};
int libinput_dispatch(struct libinput *libinput) {
  return libinput_table._libinput_dispatch(libinput);
};
struct libinput_event *libinput_get_event(struct libinput *libinput) {
  return libinput_table._libinput_get_event(libinput);
};
struct libinput *libinput_ref(struct libinput *libinput) {
  return libinput_table._libinput_ref(libinput);
};
struct libinput *libinput_unref(struct libinput *libinput) {
  return libinput_table._libinput_unref(libinput);
};
#endif
