#pragma once

#include <ioilib/dialog.hpp>
#include <ioilib/utils/format.hpp>
#include <string>

#if defined(WIN32) || defined(IOILIB_WEB)
#else
#include <signal.h>
#endif

namespace ilpanic {
template <typename... Args>
[[noreturn]] void panic(const std::string fmt, Args... args) {
  Dialog::create().show(::format(fmt, args...));
#if defined(_WIN32) && !defined(__GNUC__)
  exit(0);
  __assume(false);
#elif defined(_WIN32) && defined(__GNUC__)
  exit(0);
  __builtin_unreachable();
#else
#if !defined(IOILIB_WEB)
  raise(SIGTRAP);
#endif
  __builtin_unreachable();
#endif
}
} // namespace ilpanic

#ifdef __APPLE__
#define panic ilpanic::panic
#else
using namespace ilpanic;
#endif
