#pragma once

#ifdef _WIN32
#define IOILIB_EXPORT __declspec(dllexport)
#else
#define IOILIB_EXPORT __attribute__((visibility("default")))
#endif
