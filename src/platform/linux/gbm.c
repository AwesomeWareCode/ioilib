#include <assert.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct gbm_device;
struct gbm_surface;

static struct {
  struct gbm_device *(*_gbm_create_device)(int fd);
  struct gbm_surface *(*_gbm_surface_create)(struct gbm_device *gbm,
                                             uint32_t width, uint32_t height,
                                             uint32_t format, uint32_t flags);
  void (*_gbm_device_destroy)(struct gbm_device *gbm);
  void (*_gbm_surface_destroy)(struct gbm_surface *surface);
} gbm_table;

void *gbm_library = NULL;

bool populate_gbm_table() {
  gbm_library = dlopen("libgbm.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!gbm_library) {
    return false;
  }

  bool libloading_debug = getenv("DEBUG_LIBLOADING") != NULL;

#define LIBLOAD(x)                                                             \
  do {                                                                         \
    if (libloading_debug) {                                                    \
      printf(#x "...");                                                        \
    }                                                                          \
    gbm_table._##x = dlsym(gbm_library, #x);                                   \
                                                                               \
    if (libloading_debug) {                                                    \
      if (!gbm_table._##x) {                                                   \
        printf("not found\n");                                                 \
      } else {                                                                 \
        printf("found\n");                                                     \
      }                                                                        \
    };                                                                         \
    if (!gbm_table._##x) {                                                     \
      return false;                                                            \
    }                                                                          \
  } while (0)

  LIBLOAD(gbm_create_device);
  LIBLOAD(gbm_surface_create);
  LIBLOAD(gbm_device_destroy);
  LIBLOAD(gbm_surface_destroy);

  return true;
}

struct gbm_device *gbm_create_device(int fd) {
  return gbm_table._gbm_create_device(fd);
};
struct gbm_surface *gbm_surface_create(struct gbm_device *gbm, uint32_t width,
                                       uint32_t height, uint32_t format,
                                       uint32_t flags) {
  return gbm_table._gbm_surface_create(gbm, width, height, format, flags);
};
void gbm_device_destroy(struct gbm_device *gbm) {
  return gbm_table._gbm_device_destroy(gbm);
};
void gbm_surface_destroy(struct gbm_surface *surface) {
  return gbm_table._gbm_surface_destroy(surface);
};
