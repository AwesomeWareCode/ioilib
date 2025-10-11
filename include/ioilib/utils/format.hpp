#include <string>

#pragma once

namespace __il_format_detail {
template <typename T> void push_to_formatter(T t);

template <typename T>
  requires std::is_enum_v<T>
static void push_to_formatter(T t) {
  push_to_formatter((int)t);
};

void formatter_start();
std::string formatter_end(const std::string fmt);
std::u16string formatter_end(const std::u16string fmt);
}; // namespace __il_format_detail

/// Custom formatter function that uses Rust's instead.
template <typename... Arg>
std::string format(const std::string fmt, Arg... args) {
  __il_format_detail::formatter_start();
  int dummy[] = {
      0, ((void)__il_format_detail::push_to_formatter(std::forward<Arg>(args)),
          0)...};
  return __il_format_detail::formatter_end(fmt);
};

/// Custom formatter function that uses Rust's instead.
template <typename... Arg>
std::u16string format(const std::u16string fmt, Arg... args) {
  __il_format_detail::formatter_start();
  int dummy[] = {
      0, ((void)__il_format_detail::push_to_formatter(std::forward<Arg>(args)),
          0)...};
  return std::u16string(fmt);
};
