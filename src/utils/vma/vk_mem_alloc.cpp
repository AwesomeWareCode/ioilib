#ifndef IOILIB_WEB
#define VMA_VULKAN_VERSION 1000000
#define VMA_IMPLEMENTATION
#define VMA_DEBUG_INITIALIZE_ALLOCATIONS 1
#define VMA_MEMORY_PRIORITY 1
#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1

// #define VMA_DEBUG_LOG_FORMAT(format, ...) do { \
//        printf((format), __VA_ARGS__); \
//        printf("\n"); \
//    } while(false)
#include "vk_mem_alloc.hpp"
#endif
