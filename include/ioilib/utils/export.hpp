#pragma once

#ifdef _WIN32
#define IOILIB_EXPORT __declspec(dllexport)
#else
#define IOILIB_EXPORT __attribute__((visibility("default")))
#endif

#ifdef _WIN32
#define IOILIB_LINKAGE __cdecl
#else
#define IOILIB_LINKAGE
#endif

#ifdef IOILIB_WEB
#define IOILIB_JS_IMPORT(name)                                                 \
  extern "C" __attribute__((import_module("env"), import_name(#name)))
#else
#define IOILIB_JS_IMPORT(name)
#endif
