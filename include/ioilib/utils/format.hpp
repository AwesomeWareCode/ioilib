#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

#pragma once

// Curse you C++ for making us define template stuff within the header itself
#include "__format_internal.hpp"

/// Custom formatter function that uses Rust's instead.
template <typename... Args>
std::string format(const std::string fmt, Args... args) {
  auto formatter = __formatter_new();
  int dummy[] = {0,
                 ((void)format_arg(formatter, std::forward<Args>(args)), 0)...};
  auto st = fmt.c_str();
  char *out = (char *)malloc(255);
  memset(out, 0, 255);
  __formatter_go_u(formatter, st, fmt.size(), out, 255);
  __formatter_free(formatter);
  return std::string(out);
};

/// Custom formatter function that uses Rust's instead.
template <typename... Args>
std::u16string format(const std::u16string fmt, Args... args) {
  auto formatter = __formatter_new();
  int dummy[] = {0,
                 ((void)format_arg(formatter, std::forward<Args>(args)), 0)...};
  auto st = fmt.c_str();
  char16_t *out = (char16_t *)malloc(255 * sizeof(uint16_t));
  memset(out, 0, 255 * sizeof(uint16_t));
  __formatter_go_w(formatter, st, fmt.size(), out, 255);
  __formatter_free(formatter);
  return std::u16string(out);
};
