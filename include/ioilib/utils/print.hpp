#pragma once

#include "format.hpp"
#include <iostream>
#include <string>

/* not directly used but included for compatibility */
#include <ioilib/utils/panic.hpp>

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
