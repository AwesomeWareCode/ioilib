#include "memory.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdlib>
#include <memory.h>
#include <stdlib.h>

void *overriden_alloc(void *self, size_t size, size_t alignment,
                      VkSystemAllocationScope allocationScope) {
  return mi_malloc(size);
}

void overriden_free(void *self, void *pMemory) { return mi_free(pMemory); }

void *overriden_realloc(void *self, void *pOriginal, size_t size,
                        size_t alignment,
                        VkSystemAllocationScope allocationScope) {
  return mi_realloc(pOriginal, size);
}

const VkAllocationCallbacks gAllocator = {
    nullptr,            // pUserData
    &overriden_alloc,   // pfnAllocation
    &overriden_realloc, // pfnReallocation
    &overriden_free     // pfnFree
};