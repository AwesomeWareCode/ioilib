#include <functional>
#include <string>
#include "../types.hpp"

#pragma once

template <typename T> 
IOILIB_EXPORT void internal_formatter_push(T t);

template <typename T>
  requires std::is_enum_v<T>
static void internal_formatter_push(T t) {
  internal_formatter_push((int)t);
};

IOILIB_EXPORT std::string internal_formatter_function(std::string fmt,
                                        std::function<void()> f);
IOILIB_EXPORT std::u16string internal_formatter_function_u16(std::u16string fmt,
                                               std::function<void()> f);
/// Custom formatter function that uses Rust's instead.
template <typename... Arg>
std::string format(const std::string fmt, Arg... args) {
  return internal_formatter_function(fmt, [&]() {
    int dummy[] = {
        0, ((void)internal_formatter_push(std::forward<Arg>(args)), 0)...};
  });
};

/// Custom formatter function that uses Rust's instead.
template <typename... Arg>
std::string format(const std::u16string fmt, Arg... args) {
  return internal_formatter_function_u16(fmt, [&]() {
    int dummy[] = {
        0, ((void)internal_formatter_push(std::forward<Arg>(args)), 0)...};
  });
};
