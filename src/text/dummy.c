// Some dummy functions to make hairetsu happy

#include <hairetsu.h>

#if defined(_MSC_VER) && !defined(__clang__)
#define IOILIB_EXPORT __declspec(dllexport)
#else
#define IOILIB_EXPORT __attribute__((visibility("default")))
#endif

IOILIB_EXPORT ha_collection_t* _ha_fontcollection_from_system(bool update);

ha_collection_t* _ha_fontcollection_from_system(bool update) {
  return NULL;
}