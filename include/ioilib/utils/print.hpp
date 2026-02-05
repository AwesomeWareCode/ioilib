#pragma once

#include "format.hpp"
#include <iostream>
#include <string>

void _____internal_ioilib_message_box_panic_func_____(std::string str);

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::string fmt, Args... args) {
  std::string st = format(fmt, args...);
  std::cout << st;
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::string fmt) {
  print("{}", fmt.c_str());
};

/// Custom println function that uses Rust's instead.
template <typename... Args> void println(const std::string fmt, Args... args) {
  print(fmt + "\n", args...);
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void println(const std::string fmt) {
  print("{}\n", fmt.c_str());
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::u16string fmt, Args... args) {
  std::string st = format(fmt, args...);
  std::cout << st;
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::u16string fmt) {
  print("{}", fmt.c_str());
};

/// Custom println function that uses Rust's instead.
template <typename... Args>
void println(const std::u16string fmt, Args... args) {
  print(fmt + u"\n", args...);
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void println(const std::u16string fmt) {
  print("{}\n", fmt.c_str());
};

#ifdef WIN32
#define __panic_signal SIGSEGV
#else
#define __panic_signal SIGTRAP
#endif

#if defined(_WIN32) && !defined(__GNUC__)
/// Custom panic function that uses Rust's println instead.
#define panic(args, ...)                                                       \
  _____internal_ioilib_message_box_panic_func_____(                            \
      ::format(args, __VA_ARGS__));                                            \
  __assume(false);
#elif defined(_WIN32) && defined(__GNUC__)
/// Custom panic function that uses Rust's println instead.
#define panic(args...)                                                         \
  _____internal_ioilib_message_box_panic_func_____(::format(args));            \
  __builtin_unreachable();
#else
/// Custom panic function that uses Rust's println instead.
#define panic(args...)                                                         \
  _____internal_ioilib_message_box_panic_func_____(::format(args));            \
  __builtin_unreachable();
#endif
