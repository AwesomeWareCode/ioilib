/*
 Thin wrapper over udev that loads the functions at runtime, while appropriately
 conveying whether it's not loaded so we can skip loading it.
 */

#include <dlfcn.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/types.h>

#include <ioilib/utils/export.hpp>

#include <assert.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct udev *(*_udev_new)();
struct udev *(*_udev_ref)(struct udev *udev);
struct udev *(*_udev_unref)(struct udev *udev);
void *(*_udev_get_userdata)(struct udev *udev);
void (*_udev_set_userdata)(struct udev *udev, void *userdata);

struct udev_list_entry *(*_udev_list_entry_get_next)(
    struct udev_list_entry *list_entry);
struct udev_list_entry *(*_udev_list_entry_get_by_name)(
    struct udev_list_entry *list_entry, const char *name);
const char *(*_udev_list_entry_get_name)(struct udev_list_entry *list_entry);
const char *(*_udev_list_entry_get_value)(struct udev_list_entry *list_entry);

struct udev_device *(*_udev_device_ref)(struct udev_device *udev_device);
struct udev_device *(*_udev_device_unref)(struct udev_device *udev_device);
struct udev *(*_udev_device_get_udev)(struct udev_device *udev_device);
struct udev_device *(*_udev_device_new_from_syspath)(struct udev *udev,
                                                     const char *syspath);
struct udev_device *(*_udev_device_new_from_devnum)(struct udev *udev,
                                                    char type, dev_t devnum);
struct udev_device *(*_udev_device_new_from_subsystem_sysname)(
    struct udev *udev, const char *subsystem, const char *sysname);
struct udev_device *(*_udev_device_new_from_device_id)(struct udev *udev,
                                                       const char *id);
struct udev_device *(*_udev_device_new_from_environment)(struct udev *udev);
struct udev_device *(*_udev_device_get_parent)(struct udev_device *udev_device);
struct udev_device *(*_udev_device_get_parent_with_subsystem_devtype)(
    struct udev_device *udev_device, const char *subsystem,
    const char *devtype);
const char *(*_udev_device_get_devpath)(struct udev_device *udev_device);
const char *(*_udev_device_get_subsystem)(struct udev_device *udev_device);
const char *(*_udev_device_get_devtype)(struct udev_device *udev_device);
const char *(*_udev_device_get_syspath)(struct udev_device *udev_device);
const char *(*_udev_device_get_sysname)(struct udev_device *udev_device);
const char *(*_udev_device_get_sysnum)(struct udev_device *udev_device);
const char *(*_udev_device_get_devnode)(struct udev_device *udev_device);
int (*_udev_device_get_is_initialized)(struct udev_device *udev_device);
struct udev_list_entry *(*_udev_device_get_devlinks_list_entry)(
    struct udev_device *udev_device);
struct udev_list_entry *(*_udev_device_get_properties_list_entry)(
    struct udev_device *udev_device);
struct udev_list_entry *(*_udev_device_get_tags_list_entry)(
    struct udev_device *udev_device);
struct udev_list_entry *(*_udev_device_get_current_tags_list_entry)(
    struct udev_device *udev_device);
struct udev_list_entry *(*_udev_device_get_sysattr_list_entry)(
    struct udev_device *udev_device);
const char *(*_udev_device_get_property_value)(struct udev_device *udev_device,
                                               const char *key);
const char *(*_udev_device_get_driver)(struct udev_device *udev_device);
dev_t (*_udev_device_get_devnum)(struct udev_device *udev_device);
const char *(*_udev_device_get_action)(struct udev_device *udev_device);
unsigned long long int (*_udev_device_get_seqnum)(
    struct udev_device *udev_device);
unsigned long long int (*_udev_device_get_usec_since_initialized)(
    struct udev_device *udev_device);
const char *(*_udev_device_get_sysattr_value)(struct udev_device *udev_device,
                                              const char *sysattr);
int (*_udev_device_set_sysattr_value)(struct udev_device *udev_device,
                                      const char *sysattr, const char *value);
int (*_udev_device_has_tag)(struct udev_device *udev_device, const char *tag);
int (*_udev_device_has_current_tag)(struct udev_device *udev_device,
                                    const char *tag);

struct udev_monitor *(*_udev_monitor_ref)(struct udev_monitor *udev_monitor);
struct udev_monitor *(*_udev_monitor_unref)(struct udev_monitor *udev_monitor);
struct udev *(*_udev_monitor_get_udev)(struct udev_monitor *udev_monitor);
struct udev_monitor *(*_udev_monitor_new_from_netlink)(struct udev *udev,
                                                       const char *name);
int (*_udev_monitor_enable_receiving)(struct udev_monitor *udev_monitor);
int (*_udev_monitor_set_receive_buffer_size)(struct udev_monitor *udev_monitor,
                                             int size);
int (*_udev_monitor_get_fd)(struct udev_monitor *udev_monitor);
struct udev_device *(*_udev_monitor_receive_device)(
    struct udev_monitor *udev_monitor);
int (*_udev_monitor_filter_add_match_subsystem_devtype)(
    struct udev_monitor *udev_monitor, const char *subsystem,
    const char *devtype);
int (*_udev_monitor_filter_add_match_tag)(struct udev_monitor *udev_monitor,
                                          const char *tag);
int (*_udev_monitor_filter_update)(struct udev_monitor *udev_monitor);
int (*_udev_monitor_filter_remove)(struct udev_monitor *udev_monitor);

struct udev_enumerate *(*_udev_enumerate_ref)(
    struct udev_enumerate *udev_enumerate);
struct udev_enumerate *(*_udev_enumerate_unref)(
    struct udev_enumerate *udev_enumerate);
struct udev *(*_udev_enumerate_get_udev)(struct udev_enumerate *udev_enumerate);
struct udev_enumerate *(*_udev_enumerate_new)(struct udev *udev);
int (*_udev_enumerate_add_match_subsystem)(
    struct udev_enumerate *udev_enumerate, const char *subsystem);
int (*_udev_enumerate_add_nomatch_subsystem)(
    struct udev_enumerate *udev_enumerate, const char *subsystem);
int (*_udev_enumerate_add_match_sysattr)(struct udev_enumerate *udev_enumerate,
                                         const char *sysattr,
                                         const char *value);
int (*_udev_enumerate_add_nomatch_sysattr)(
    struct udev_enumerate *udev_enumerate, const char *sysattr,
    const char *value);
int (*_udev_enumerate_add_match_property)(struct udev_enumerate *udev_enumerate,
                                          const char *property,
                                          const char *value);
int (*_udev_enumerate_add_match_sysname)(struct udev_enumerate *udev_enumerate,
                                         const char *sysname);
int (*_udev_enumerate_add_match_tag)(struct udev_enumerate *udev_enumerate,
                                     const char *tag);
int (*_udev_enumerate_add_match_parent)(struct udev_enumerate *udev_enumerate,
                                        struct udev_device *parent);
int (*_udev_enumerate_add_match_is_initialized)(
    struct udev_enumerate *udev_enumerate);
int (*_udev_enumerate_add_syspath)(struct udev_enumerate *udev_enumerate,
                                   const char *syspath);
int (*_udev_enumerate_scan_devices)(struct udev_enumerate *udev_enumerate);
int (*_udev_enumerate_scan_subsystems)(struct udev_enumerate *udev_enumerate);
struct udev_list_entry *(*_udev_enumerate_get_list_entry)(
    struct udev_enumerate *udev_enumerate);

struct udev_queue *(*_udev_queue_ref)(struct udev_queue *udev_queue);
struct udev_queue *(*_udev_queue_unref)(struct udev_queue *udev_queue);
struct udev *(*_udev_queue_get_udev)(struct udev_queue *udev_queue);
struct udev_queue *(*_udev_queue_new)(struct udev *udev);
int (*_udev_queue_get_udev_is_active)(struct udev_queue *udev_queue);
int (*_udev_queue_get_queue_is_empty)(struct udev_queue *udev_queue);
int (*_udev_queue_get_fd)(struct udev_queue *udev_queue);
int (*_udev_queue_flush)(struct udev_queue *udev_queue);

struct udev_hwdb *(*_udev_hwdb_new)(struct udev *udev);
struct udev_hwdb *(*_udev_hwdb_ref)(struct udev_hwdb *hwdb);
struct udev_hwdb *(*_udev_hwdb_unref)(struct udev_hwdb *hwdb);
struct udev_list_entry *(*_udev_hwdb_get_properties_list_entry)(
    struct udev_hwdb *hwdb, const char *modalias, unsigned flags);
int (*_udev_util_encode_string)(const char *str, char *str_enc, size_t len);

static void *udev_library = NULL;

struct udev *udev_new(void) {
  if (udev_library != NULL) {
    goto udev_new_call;
  }
  udev_library = dlopen("libudev.so", RTLD_LAZY | RTLD_GLOBAL);
  assert(udev_library);

  bool libloading_debug = getenv("DEBUG_LIBLOADING") != NULL;

#define LIBLOAD(x)                                                             \
  do {                                                                         \
    if (libloading_debug) {                                                    \
      printf(#x "...");                                                        \
    }                                                                          \
    _##x = dlsym(udev_library, #x);                                            \
    if (libloading_debug) {                                                    \
      if (!_##x) {                                                             \
        printf("not found\n");                                                 \
      } else {                                                                 \
        printf("found\n");                                                     \
      }                                                                        \
    };                                                                         \
  } while (0)

  LIBLOAD(udev_new);
  LIBLOAD(udev_ref);
  LIBLOAD(udev_unref);
  LIBLOAD(udev_get_userdata);
  LIBLOAD(udev_set_userdata);
  LIBLOAD(udev_list_entry_get_next);
  LIBLOAD(udev_list_entry_get_by_name);
  LIBLOAD(udev_list_entry_get_name);
  LIBLOAD(udev_list_entry_get_value);
  LIBLOAD(udev_device_ref);
  LIBLOAD(udev_device_unref);
  LIBLOAD(udev_device_get_udev);
  LIBLOAD(udev_device_new_from_syspath);
  LIBLOAD(udev_device_new_from_devnum);
  LIBLOAD(udev_device_new_from_subsystem_sysname);
  LIBLOAD(udev_device_new_from_device_id);
  LIBLOAD(udev_device_new_from_environment);
  LIBLOAD(udev_device_get_parent);
  LIBLOAD(udev_device_get_parent_with_subsystem_devtype);
  LIBLOAD(udev_device_get_devpath);
  LIBLOAD(udev_device_get_subsystem);
  LIBLOAD(udev_device_get_devtype);
  LIBLOAD(udev_device_get_syspath);
  LIBLOAD(udev_device_get_sysname);
  LIBLOAD(udev_device_get_sysnum);
  LIBLOAD(udev_device_get_devnode);
  LIBLOAD(udev_device_get_is_initialized);
  LIBLOAD(udev_device_get_devlinks_list_entry);
  LIBLOAD(udev_device_get_properties_list_entry);
  LIBLOAD(udev_device_get_tags_list_entry);
  LIBLOAD(udev_device_get_current_tags_list_entry);
  LIBLOAD(udev_device_get_sysattr_list_entry);
  LIBLOAD(udev_device_get_property_value);
  LIBLOAD(udev_device_get_driver);
  LIBLOAD(udev_device_get_devnum);
  LIBLOAD(udev_device_get_action);
  LIBLOAD(udev_device_get_seqnum);
  LIBLOAD(udev_device_get_usec_since_initialized);
  LIBLOAD(udev_device_get_sysattr_value);
  LIBLOAD(udev_device_set_sysattr_value);
  LIBLOAD(udev_device_has_tag);
  LIBLOAD(udev_device_has_current_tag);
  LIBLOAD(udev_monitor_ref);
  LIBLOAD(udev_monitor_unref);
  LIBLOAD(udev_monitor_get_udev);
  LIBLOAD(udev_monitor_new_from_netlink);
  LIBLOAD(udev_monitor_enable_receiving);
  LIBLOAD(udev_monitor_set_receive_buffer_size);
  LIBLOAD(udev_monitor_get_fd);
  LIBLOAD(udev_monitor_receive_device);
  LIBLOAD(udev_monitor_filter_add_match_subsystem_devtype);
  LIBLOAD(udev_monitor_filter_add_match_tag);
  LIBLOAD(udev_monitor_filter_update);
  LIBLOAD(udev_monitor_filter_remove);
  LIBLOAD(udev_enumerate_ref);
  LIBLOAD(udev_enumerate_unref);
  LIBLOAD(udev_enumerate_get_udev);
  LIBLOAD(udev_enumerate_new);
  LIBLOAD(udev_enumerate_add_match_subsystem);
  LIBLOAD(udev_enumerate_add_nomatch_subsystem);
  LIBLOAD(udev_enumerate_add_match_sysattr);
  LIBLOAD(udev_enumerate_add_nomatch_sysattr);
  LIBLOAD(udev_enumerate_add_match_property);
  LIBLOAD(udev_enumerate_add_match_sysname);
  LIBLOAD(udev_enumerate_add_match_tag);
  LIBLOAD(udev_enumerate_add_match_parent);
  LIBLOAD(udev_enumerate_add_match_is_initialized);
  LIBLOAD(udev_enumerate_add_syspath);
  LIBLOAD(udev_enumerate_scan_devices);
  LIBLOAD(udev_enumerate_scan_subsystems);
  LIBLOAD(udev_enumerate_get_list_entry);
  LIBLOAD(udev_queue_ref);
  LIBLOAD(udev_queue_unref);
  LIBLOAD(udev_queue_get_udev);
  LIBLOAD(udev_queue_new);
  LIBLOAD(udev_queue_get_udev_is_active);
  LIBLOAD(udev_queue_get_queue_is_empty);
  LIBLOAD(udev_queue_get_fd);
  LIBLOAD(udev_queue_flush);
  LIBLOAD(udev_hwdb_new);
  LIBLOAD(udev_hwdb_ref);
  LIBLOAD(udev_hwdb_unref);
  LIBLOAD(udev_hwdb_get_properties_list_entry);
  LIBLOAD(udev_util_encode_string);

udev_new_call:
  assert(_udev_new && "tried to call udev_new when there's an "
                      "unresolved reference to it. ...what the fuck kind of "
                      "future are you seeing this in where they "
                      "renamed/removed this function?");
  return _udev_new();
};

struct udev *udev_ref(struct udev *udev) {
  assert(_udev_ref &&
         "tried to call udev_ref when there's an unresolved reference to it");
  return _udev_ref(udev);
};
struct udev *udev_unref(struct udev *udev) {
  assert(_udev_unref &&
         "tried to call udev_unref when there's an unresolved reference to it");
  return _udev_unref(udev);
};
void *udev_get_userdata(struct udev *udev) {
  assert(_udev_get_userdata && "tried to call udev_get_userdata when there's "
                               "an unresolved reference to it");
  return _udev_get_userdata(udev);
};
void udev_set_userdata(struct udev *udev, void *userdata) {
  assert(_udev_set_userdata && "tried to call udev_set_userdata when there's "
                               "an unresolved reference to it");
  return _udev_set_userdata(udev, userdata);
};

struct udev_list_entry *
udev_list_entry_get_next(struct udev_list_entry *list_entry) {
  assert(_udev_list_entry_get_next &&
         "tried to call udev_list_entry_get_next when there's an unresolved "
         "reference to it");
  return _udev_list_entry_get_next(list_entry);
};
struct udev_list_entry *
udev_list_entry_get_by_name(struct udev_list_entry *list_entry,
                            const char *name) {
  assert(_udev_list_entry_get_by_name &&
         "tried to call udev_list_entry_get_by_name when there's an unresolved "
         "reference to it");
  return _udev_list_entry_get_by_name(list_entry, name);
};
const char *udev_list_entry_get_name(struct udev_list_entry *list_entry) {
  assert(_udev_list_entry_get_name &&
         "tried to call udev_list_entry_get_name when there's an unresolved "
         "reference to it");
  return _udev_list_entry_get_name(list_entry);
};
const char *udev_list_entry_get_value(struct udev_list_entry *list_entry) {
  assert(_udev_list_entry_get_value &&
         "tried to call udev_list_entry_get_value when there's an unresolved "
         "reference to it");
  return _udev_list_entry_get_value(list_entry);
};

struct udev_device *udev_device_ref(struct udev_device *udev_device) {
  assert(_udev_device_ref && "tried to call udev_device_ref when there's an "
                             "unresolved reference to it");
  return _udev_device_ref(udev_device);
};
struct udev_device *udev_device_unref(struct udev_device *udev_device) {
  assert(_udev_device_unref && "tried to call udev_device_unref when there's "
                               "an unresolved reference to it");
  return _udev_device_unref(udev_device);
};
struct udev *udev_device_get_udev(struct udev_device *udev_device) {
  assert(_udev_device_get_udev && "tried to call udev_device_get_udev when "
                                  "there's an unresolved reference to it");
  return _udev_device_get_udev(udev_device);
};
struct udev_device *udev_device_new_from_syspath(struct udev *udev,
                                                 const char *syspath) {
  assert(_udev_device_new_from_syspath &&
         "tried to call udev_device_new_from_syspath when there's an "
         "unresolved reference to it");
  return _udev_device_new_from_syspath(udev, syspath);
};
struct udev_device *udev_device_new_from_devnum(struct udev *udev, char type,
                                                dev_t devnum) {
  assert(_udev_device_new_from_devnum &&
         "tried to call udev_device_new_from_devnum when there's an unresolved "
         "reference to it");
  return _udev_device_new_from_devnum(udev, type, devnum);
};
struct udev_device *
udev_device_new_from_subsystem_sysname(struct udev *udev, const char *subsystem,
                                       const char *sysname) {
  assert(_udev_device_new_from_subsystem_sysname &&
         "tried to call udev_device_new_from_subsystem_sysname when there's an "
         "unresolved reference to it");
  return _udev_device_new_from_subsystem_sysname(udev, subsystem, sysname);
};
struct udev_device *udev_device_new_from_device_id(struct udev *udev,
                                                   const char *id) {
  assert(_udev_device_new_from_device_id &&
         "tried to call udev_device_new_from_device_id when there's an "
         "unresolved reference to it");
  return _udev_device_new_from_device_id(udev, id);
};
struct udev_device *udev_device_new_from_environment(struct udev *udev) {
  assert(_udev_device_new_from_environment &&
         "tried to call udev_device_new_from_environment when there's an "
         "unresolved reference to it");
  return _udev_device_new_from_environment(udev);
};
struct udev_device *udev_device_get_parent(struct udev_device *udev_device) {
  assert(_udev_device_get_parent && "tried to call udev_device_get_parent when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_parent(udev_device);
};
struct udev_device *
udev_device_get_parent_with_subsystem_devtype(struct udev_device *udev_device,
                                              const char *subsystem,
                                              const char *devtype) {
  assert(_udev_device_get_parent_with_subsystem_devtype &&
         "tried to call udev_device_get_parent_with_subsystem_devtype when "
         "there's an unresolved reference to it");
  return _udev_device_get_parent_with_subsystem_devtype(udev_device, subsystem,
                                                        devtype);
};
const char *udev_device_get_devpath(struct udev_device *udev_device) {
  assert(_udev_device_get_devpath &&
         "tried to call udev_device_get_devpath when there's an unresolved "
         "reference to it");
  return _udev_device_get_devpath(udev_device);
};
const char *udev_device_get_subsystem(struct udev_device *udev_device) {
  assert(_udev_device_get_subsystem &&
         "tried to call udev_device_get_subsystem when there's an unresolved "
         "reference to it");
  return _udev_device_get_subsystem(udev_device);
};
const char *udev_device_get_devtype(struct udev_device *udev_device) {
  assert(_udev_device_get_devtype &&
         "tried to call udev_device_get_devtype when there's an unresolved "
         "reference to it");
  return _udev_device_get_devtype(udev_device);
};
const char *udev_device_get_syspath(struct udev_device *udev_device) {
  assert(_udev_device_get_syspath &&
         "tried to call udev_device_get_syspath when there's an unresolved "
         "reference to it");
  return _udev_device_get_syspath(udev_device);
};
const char *udev_device_get_sysname(struct udev_device *udev_device) {
  assert(_udev_device_get_sysname &&
         "tried to call udev_device_get_sysname when there's an unresolved "
         "reference to it");
  return _udev_device_get_sysname(udev_device);
};
const char *udev_device_get_sysnum(struct udev_device *udev_device) {
  assert(_udev_device_get_sysnum && "tried to call udev_device_get_sysnum when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_sysnum(udev_device);
};
const char *udev_device_get_devnode(struct udev_device *udev_device) {
  assert(_udev_device_get_devnode &&
         "tried to call udev_device_get_devnode when there's an unresolved "
         "reference to it");
  return _udev_device_get_devnode(udev_device);
};
int udev_device_get_is_initialized(struct udev_device *udev_device) {
  assert(_udev_device_get_is_initialized &&
         "tried to call udev_device_get_is_initialized when there's an "
         "unresolved reference to it");
  return _udev_device_get_is_initialized(udev_device);
};
struct udev_list_entry *
udev_device_get_devlinks_list_entry(struct udev_device *udev_device) {
  assert(_udev_device_get_devlinks_list_entry &&
         "tried to call udev_device_get_devlinks_list_entry when there's an "
         "unresolved reference to it");
  return _udev_device_get_devlinks_list_entry(udev_device);
};
struct udev_list_entry *
udev_device_get_properties_list_entry(struct udev_device *udev_device) {
  assert(_udev_device_get_properties_list_entry &&
         "tried to call udev_device_get_properties_list_entry when there's an "
         "unresolved reference to it");
  return _udev_device_get_properties_list_entry(udev_device);
};
struct udev_list_entry *
udev_device_get_tags_list_entry(struct udev_device *udev_device) {
  assert(_udev_device_get_tags_list_entry &&
         "tried to call udev_device_get_tags_list_entry when there's an "
         "unresolved reference to it");
  return _udev_device_get_tags_list_entry(udev_device);
};
struct udev_list_entry *
udev_device_get_current_tags_list_entry(struct udev_device *udev_device) {
  assert(_udev_device_get_current_tags_list_entry &&
         "tried to call udev_device_get_current_tags_list_entry when there's "
         "an unresolved reference to it");
  return _udev_device_get_current_tags_list_entry(udev_device);
};
struct udev_list_entry *
udev_device_get_sysattr_list_entry(struct udev_device *udev_device) {
  assert(_udev_device_get_sysattr_list_entry &&
         "tried to call udev_device_get_sysattr_list_entry when there's an "
         "unresolved reference to it");
  return _udev_device_get_sysattr_list_entry(udev_device);
};
const char *udev_device_get_property_value(struct udev_device *udev_device,
                                           const char *key) {
  assert(_udev_device_get_property_value &&
         "tried to call udev_device_get_property_value when there's an "
         "unresolved reference to it");
  return _udev_device_get_property_value(udev_device, key);
};
const char *udev_device_get_driver(struct udev_device *udev_device) {
  assert(_udev_device_get_driver && "tried to call udev_device_get_driver when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_driver(udev_device);
};
dev_t udev_device_get_devnum(struct udev_device *udev_device) {
  assert(_udev_device_get_devnum && "tried to call udev_device_get_devnum when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_devnum(udev_device);
};
const char *udev_device_get_action(struct udev_device *udev_device) {
  assert(_udev_device_get_action && "tried to call udev_device_get_action when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_action(udev_device);
};
unsigned long long int udev_device_get_seqnum(struct udev_device *udev_device) {
  assert(_udev_device_get_seqnum && "tried to call udev_device_get_seqnum when "
                                    "there's an unresolved reference to it");
  return _udev_device_get_seqnum(udev_device);
};
unsigned long long int
udev_device_get_usec_since_initialized(struct udev_device *udev_device) {
  assert(_udev_device_get_usec_since_initialized &&
         "tried to call udev_device_get_usec_since_initialized when there's an "
         "unresolved reference to it");
  return _udev_device_get_usec_since_initialized(udev_device);
};
const char *udev_device_get_sysattr_value(struct udev_device *udev_device,
                                          const char *sysattr) {
  assert(_udev_device_get_sysattr_value &&
         "tried to call udev_device_get_sysattr_value when there's an "
         "unresolved reference to it");
  return _udev_device_get_sysattr_value(udev_device, sysattr);
};
int udev_device_set_sysattr_value(struct udev_device *udev_device,
                                  const char *sysattr, const char *value) {
  assert(_udev_device_set_sysattr_value &&
         "tried to call udev_device_set_sysattr_value when there's an "
         "unresolved reference to it");
  return _udev_device_set_sysattr_value(udev_device, sysattr, value);
};
int udev_device_has_tag(struct udev_device *udev_device, const char *tag) {
  assert(_udev_device_has_tag && "tried to call udev_device_has_tag when "
                                 "there's an unresolved reference to it");
  return _udev_device_has_tag(udev_device, tag);
};
int udev_device_has_current_tag(struct udev_device *udev_device,
                                const char *tag) {
  assert(_udev_device_has_current_tag &&
         "tried to call udev_device_has_current_tag when there's an unresolved "
         "reference to it");
  return _udev_device_has_current_tag(udev_device, tag);
};

struct udev_monitor *udev_monitor_ref(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_ref && "tried to call udev_monitor_ref when there's an "
                              "unresolved reference to it");
  return _udev_monitor_ref(udev_monitor);
};
struct udev_monitor *udev_monitor_unref(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_unref && "tried to call udev_monitor_unref when there's "
                                "an unresolved reference to it");
  return _udev_monitor_unref(udev_monitor);
};
struct udev *udev_monitor_get_udev(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_get_udev && "tried to call udev_monitor_get_udev when "
                                   "there's an unresolved reference to it");
  return _udev_monitor_get_udev(udev_monitor);
};
struct udev_monitor *udev_monitor_new_from_netlink(struct udev *udev,
                                                   const char *name) {
  assert(_udev_monitor_new_from_netlink &&
         "tried to call udev_monitor_new_from_netlink when there's an "
         "unresolved reference to it");
  return _udev_monitor_new_from_netlink(udev, name);
};
int udev_monitor_enable_receiving(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_enable_receiving &&
         "tried to call udev_monitor_enable_receiving when there's an "
         "unresolved reference to it");
  return _udev_monitor_enable_receiving(udev_monitor);
};
int udev_monitor_set_receive_buffer_size(struct udev_monitor *udev_monitor,
                                         int size) {
  assert(_udev_monitor_set_receive_buffer_size &&
         "tried to call udev_monitor_set_receive_buffer_size when there's an "
         "unresolved reference to it");
  return _udev_monitor_set_receive_buffer_size(udev_monitor, size);
};
int udev_monitor_get_fd(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_get_fd && "tried to call udev_monitor_get_fd when "
                                 "there's an unresolved reference to it");
  return _udev_monitor_get_fd(udev_monitor);
};
struct udev_device *
udev_monitor_receive_device(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_receive_device &&
         "tried to call udev_monitor_receive_device when there's an unresolved "
         "reference to it");
  return _udev_monitor_receive_device(udev_monitor);
};
int udev_monitor_filter_add_match_subsystem_devtype(
    struct udev_monitor *udev_monitor, const char *subsystem,
    const char *devtype) {
  assert(_udev_monitor_filter_add_match_subsystem_devtype &&
         "tried to call udev_monitor_filter_add_match_subsystem_devtype when "
         "there's an unresolved reference to it");
  return _udev_monitor_filter_add_match_subsystem_devtype(udev_monitor,
                                                          subsystem, devtype);
};
int udev_monitor_filter_add_match_tag(struct udev_monitor *udev_monitor,
                                      const char *tag) {
  assert(_udev_monitor_filter_add_match_tag &&
         "tried to call udev_monitor_filter_add_match_tag when there's an "
         "unresolved reference to it");
  return _udev_monitor_filter_add_match_tag(udev_monitor, tag);
};
int udev_monitor_filter_update(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_filter_update &&
         "tried to call udev_monitor_filter_update when there's an unresolved "
         "reference to it");
  return _udev_monitor_filter_update(udev_monitor);
};
int udev_monitor_filter_remove(struct udev_monitor *udev_monitor) {
  assert(_udev_monitor_filter_remove &&
         "tried to call udev_monitor_filter_remove when there's an unresolved "
         "reference to it");
  return _udev_monitor_filter_remove(udev_monitor);
};

struct udev_enumerate *
udev_enumerate_ref(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_ref && "tried to call udev_enumerate_ref when there's "
                                "an unresolved reference to it");
  return _udev_enumerate_ref(udev_enumerate);
};
struct udev_enumerate *
udev_enumerate_unref(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_unref && "tried to call udev_enumerate_unref when "
                                  "there's an unresolved reference to it");
  return _udev_enumerate_unref(udev_enumerate);
};
struct udev *udev_enumerate_get_udev(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_get_udev &&
         "tried to call udev_enumerate_get_udev when there's an unresolved "
         "reference to it");
  return _udev_enumerate_get_udev(udev_enumerate);
};
struct udev_enumerate *udev_enumerate_new(struct udev *udev) {
  assert(_udev_enumerate_new && "tried to call udev_enumerate_new when there's "
                                "an unresolved reference to it");
  return _udev_enumerate_new(udev);
};
int udev_enumerate_add_match_subsystem(struct udev_enumerate *udev_enumerate,
                                       const char *subsystem) {
  assert(_udev_enumerate_add_match_subsystem &&
         "tried to call udev_enumerate_add_match_subsystem when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_subsystem(udev_enumerate, subsystem);
};
int udev_enumerate_add_nomatch_subsystem(struct udev_enumerate *udev_enumerate,
                                         const char *subsystem) {
  assert(_udev_enumerate_add_nomatch_subsystem &&
         "tried to call udev_enumerate_add_nomatch_subsystem when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_nomatch_subsystem(udev_enumerate, subsystem);
};
int udev_enumerate_add_match_sysattr(struct udev_enumerate *udev_enumerate,
                                     const char *sysattr, const char *value) {
  assert(_udev_enumerate_add_match_sysattr &&
         "tried to call udev_enumerate_add_match_sysattr when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_sysattr(udev_enumerate, sysattr, value);
};
int udev_enumerate_add_nomatch_sysattr(struct udev_enumerate *udev_enumerate,
                                       const char *sysattr, const char *value) {
  assert(_udev_enumerate_add_nomatch_sysattr &&
         "tried to call udev_enumerate_add_nomatch_sysattr when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_nomatch_sysattr(udev_enumerate, sysattr, value);
};
int udev_enumerate_add_match_property(struct udev_enumerate *udev_enumerate,
                                      const char *property, const char *value) {
  assert(_udev_enumerate_add_match_property &&
         "tried to call udev_enumerate_add_match_property when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_property(udev_enumerate, property, value);
};
int udev_enumerate_add_match_sysname(struct udev_enumerate *udev_enumerate,
                                     const char *sysname) {
  assert(_udev_enumerate_add_match_sysname &&
         "tried to call udev_enumerate_add_match_sysname when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_sysname(udev_enumerate, sysname);
};
int udev_enumerate_add_match_tag(struct udev_enumerate *udev_enumerate,
                                 const char *tag) {
  assert(_udev_enumerate_add_match_tag &&
         "tried to call udev_enumerate_add_match_tag when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_tag(udev_enumerate, tag);
};
int udev_enumerate_add_match_parent(struct udev_enumerate *udev_enumerate,
                                    struct udev_device *parent) {
  assert(_udev_enumerate_add_match_parent &&
         "tried to call udev_enumerate_add_match_parent when there's an "
         "unresolved reference to it");
  return _udev_enumerate_add_match_parent(udev_enumerate, parent);
};
int udev_enumerate_add_match_is_initialized(
    struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_add_match_is_initialized &&
         "tried to call udev_enumerate_add_match_is_initialized when there's "
         "an unresolved reference to it");
  return _udev_enumerate_add_match_is_initialized(udev_enumerate);
};
int udev_enumerate_add_syspath(struct udev_enumerate *udev_enumerate,
                               const char *syspath) {
  assert(_udev_enumerate_add_syspath &&
         "tried to call udev_enumerate_add_syspath when there's an unresolved "
         "reference to it");
  return _udev_enumerate_add_syspath(udev_enumerate, syspath);
};
int udev_enumerate_scan_devices(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_scan_devices &&
         "tried to call udev_enumerate_scan_devices when there's an unresolved "
         "reference to it");
  return _udev_enumerate_scan_devices(udev_enumerate);
};
int udev_enumerate_scan_subsystems(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_scan_subsystems &&
         "tried to call udev_enumerate_scan_subsystems when there's an "
         "unresolved reference to it");
  return _udev_enumerate_scan_subsystems(udev_enumerate);
};
struct udev_list_entry *
udev_enumerate_get_list_entry(struct udev_enumerate *udev_enumerate) {
  assert(_udev_enumerate_get_list_entry &&
         "tried to call udev_enumerate_get_list_entry when there's an "
         "unresolved reference to it");
  return _udev_enumerate_get_list_entry(udev_enumerate);
};

struct udev_queue *udev_queue_ref(struct udev_queue *udev_queue) {
  assert(_udev_queue_ref && "tried to call udev_queue_ref when there's an "
                            "unresolved reference to it");
  return _udev_queue_ref(udev_queue);
};
struct udev_queue *udev_queue_unref(struct udev_queue *udev_queue) {
  assert(_udev_queue_unref && "tried to call udev_queue_unref when there's an "
                              "unresolved reference to it");
  return _udev_queue_unref(udev_queue);
};
struct udev *udev_queue_get_udev(struct udev_queue *udev_queue) {
  assert(_udev_queue_get_udev && "tried to call udev_queue_get_udev when "
                                 "there's an unresolved reference to it");
  return _udev_queue_get_udev(udev_queue);
};
struct udev_queue *udev_queue_new(struct udev *udev) {
  assert(_udev_queue_new && "tried to call udev_queue_new when there's an "
                            "unresolved reference to it");
  return _udev_queue_new(udev);
};
int udev_queue_get_udev_is_active(struct udev_queue *udev_queue) {
  assert(_udev_queue_get_udev_is_active &&
         "tried to call udev_queue_get_udev_is_active when there's an "
         "unresolved reference to it");
  return _udev_queue_get_udev_is_active(udev_queue);
};
int udev_queue_get_queue_is_empty(struct udev_queue *udev_queue) {
  assert(_udev_queue_get_queue_is_empty &&
         "tried to call udev_queue_get_queue_is_empty when there's an "
         "unresolved reference to it");
  return _udev_queue_get_queue_is_empty(udev_queue);
};
int udev_queue_get_fd(struct udev_queue *udev_queue) {
  assert(_udev_queue_get_fd && "tried to call udev_queue_get_fd when there's "
                               "an unresolved reference to it");
  return _udev_queue_get_fd(udev_queue);
};
int udev_queue_flush(struct udev_queue *udev_queue) {
  assert(_udev_queue_flush && "tried to call udev_queue_flush when there's an "
                              "unresolved reference to it");
  return _udev_queue_flush(udev_queue);
};

struct udev_hwdb *udev_hwdb_new(struct udev *udev) {
  assert(
      _udev_hwdb_new &&
      "tried to call udev_hwdb_new when there's an unresolved reference to it");
  return _udev_hwdb_new(udev);
};
struct udev_hwdb *udev_hwdb_ref(struct udev_hwdb *hwdb) {
  assert(
      _udev_hwdb_ref &&
      "tried to call udev_hwdb_ref when there's an unresolved reference to it");
  return _udev_hwdb_ref(hwdb);
};
struct udev_hwdb *udev_hwdb_unref(struct udev_hwdb *hwdb) {
  assert(_udev_hwdb_unref && "tried to call udev_hwdb_unref when there's an "
                             "unresolved reference to it");
  return _udev_hwdb_unref(hwdb);
};
struct udev_list_entry *
udev_hwdb_get_properties_list_entry(struct udev_hwdb *hwdb,
                                    const char *modalias, unsigned flags) {
  assert(_udev_hwdb_get_properties_list_entry &&
         "tried to call udev_hwdb_get_properties_list_entry when there's an "
         "unresolved reference to it");
  return _udev_hwdb_get_properties_list_entry(hwdb, modalias, flags);
};
IOILIB_EXPORT int udev_util_encode_string(const char *str, char *str_enc,
                                          size_t len) {
  assert(_udev_util_encode_string &&
         "tried to call udev_util_encode_string when there's an unresolved "
         "reference to it");
  return _udev_util_encode_string(str, str_enc, len);
};

#ifdef __cplusplus
}
#endif
