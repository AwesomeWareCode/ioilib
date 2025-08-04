// Some dummy functions to make hairetsu happy

#include <hairetsu.h>

#ifdef WIN32
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
ha_collection_t *
_ha_fontcollection_from_system(bool update) {
  return NULL;
}