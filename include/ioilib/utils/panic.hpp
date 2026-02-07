#include <ioilib/dialog.hpp>

#pragma once

#if defined(_WIN32) && !defined(__GNUC__)
#define panic(args, ...)                                                       \
  DialogBox::create().show(::format(args));                                    \
  exit(0);                                                                     \
  __assume(false);
#elif defined(_WIN32) && defined(__GNUC__)
#define panic(args...)                                                         \
  DialogBox::create().show(::format(args));                                    \
  exit(0);                                                                     \
  __builtin_unreachable();
#else
#include <signal.h>
#define panic(args...)                                                         \
  DialogBox::create().show(::format(args));                                    \
  raise(SIGTRAP);                                                              \
  __builtin_unreachable();
#endif
