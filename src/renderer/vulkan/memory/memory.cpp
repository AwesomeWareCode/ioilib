#include "memory.hpp"
#include <cstdlib>
#include <memory.h>
#include <stdlib.h>

void *overriden_alloc(void *self, size_t size, size_t alignment,
                      VkSystemAllocationScope allocationScope) {
#ifndef WIN32
  return mi_malloc(size);
#else
  return malloc(size);
#endif
}

void overriden_free(void *self, void *pMemory) {
#ifndef WIN32
  return mi_free(pMemory);
#else
  return free(pMemory);
#endif
}

void *overriden_realloc(void *self, void *pOriginal, size_t size,
                        size_t alignment,
                        VkSystemAllocationScope allocationScope) {
#ifndef WIN32
  return mi_realloc(pOriginal, size);
#else
  return realloc(pOriginal, size);
#endif
}

// const VkAllocationCallbacks gAllocator = {
//     nullptr,            // pUserData
//     &overriden_alloc,   // pfnAllocation
//     &overriden_realloc, // pfnReallocation
//     &overriden_free     // pfnFree
// };