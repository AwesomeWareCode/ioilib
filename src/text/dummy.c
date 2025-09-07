// Some dummy functions to make hairetsu happy

#include <hairetsu.h>

#ifdef _WIN32
__declspec(dllexport) ha_collection_t*
#else
__attribute__((visibility("default"))) ha_collection_t*
#endif
_ha_fontcollection_from_system(bool update) {
  return NULL;
}