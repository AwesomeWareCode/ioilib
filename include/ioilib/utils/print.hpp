#include <csignal>
#include <cstdint>
#include <iterator>
#include <string>
#include <type_traits>
#include <utility>

#pragma once

// Union that represents a valid argument to print.
// This is internal, do not use it.
typedef union __print_val {
  bool a;
  int8_t b;
  int16_t c;
  int32_t d;
  uint8_t e;
  uint16_t f;
  uint32_t g;
  char h;
  char *i;
  int64_t j;
  uint64_t k;
  const char *l;
  float m;
  double n;
} __print_val;

// Class that represents a valid argument to print.
// This is internal, do not use it.
class __print_arg {
private:
  enum class type {
    Bool = 0,
    Int8,
    Int16,
    Int32,
    Uint8,
    Uint16,
    Uint32,
    Char,
    CharArray,
    Int64,
    Uint64,
    ConstCharArray,
    Float,
    Double,
  } type;
  __print_val val;

  __print_arg(enum type type, __print_val val) : type(type), val(val) {};

public:
  // this is the only time you will catch me using function overloading.
  static __print_arg from(int8_t v) {
    return __print_arg(type::Int8, {.b = v});
  };
  static __print_arg from(int16_t v) {
    return __print_arg(type::Int16, {.c = v});
  };
  static __print_arg from(int32_t v) {
    return __print_arg(type::Int32, {.d = v});
  };
  static __print_arg from(uint8_t v) {
    return __print_arg(type::Uint8, {.e = v});
  };
  static __print_arg from(uint16_t v) {
    return __print_arg(type::Uint16, {.f = v});
  };
  static __print_arg from(uint32_t v) {
    return __print_arg(type::Uint32, {.g = v});
  };
  static __print_arg from(char v) { return __print_arg(type::Char, {.h = v}); }
  static __print_arg from(char *v) {
    return __print_arg(type::CharArray, {.i = v});
  }
  static __print_arg from(int64_t v) {
    return __print_arg(type::Int64, {.j = v});
  };
  static __print_arg from(uint64_t v) {
    return __print_arg(type::Uint64, {.k = v});
  };

  static __print_arg from(const char *v) {
    return __print_arg(type::CharArray, {.l = (char *)v});
  }

  // inline static __print_arg from(std::string v) {
  // return __print_arg::from(v.c_str());
  // }

  static __print_arg from(float v) {
    return __print_arg(type::Float, {.m = v});
  };
  static __print_arg from(double v) {
    return __print_arg(type::Double, {.n = v});
  };
};

extern "C" void __printer_clear();
extern "C" void __printer_push(__print_arg val);
extern "C" void __printer_go_u(const char *fmt, size_t strlen);
extern "C" void __printer_go_w(const char16_t *fmt, size_t strlen);

template <typename T> __print_arg print_arg(T t) {
  __print_arg h = __print_arg::from(t);
  __printer_push(h);
  return h;
}

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::string fmt, Args... args) {
  __printer_clear();
  int dummy[] = {0, ((void)print_arg(std::forward<Args>(args)), 0)...};
  auto st = fmt.c_str();
  __printer_go_u(st, fmt.size());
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
  __printer_clear();
  int dummy[] = {0, ((void)print_arg(std::forward<Args>(args)), 0)...};
  auto st = fmt.c_str();
  __printer_go_w(st, fmt.size());
};

/// Custom print function that uses Rust's instead.
template <typename... Args> void print(const std::u16string fmt) {
  print(u"{}", fmt.c_str());
};

/// Custom println function that uses Rust's instead.
template <typename... Args>
void println(const std::u16string fmt, Args... args) {
  print(fmt + u"\n", args...);
};

/// Custom print function that uses Rust's instead (UTF-16).
template <typename... Args> void println(const std::u16string fmt) {
  print(u"{}\n", fmt.c_str());
};

#ifdef __MINGW32__
#define __panic_signal SIGSEGV
#else
#define __panic_signal SIGTRAP
#endif

#if defined(_MSC_VER) && !defined(__clang__)
/// Custom panic function that uses Rust's println instead.
#define panic(args...)                                                         \
  println(args);                                                               \
  raise(__panic_signal);                                                       \
  exit(__panic_signal);                                                        \
  __assume(false);
#else
/// Custom panic function that uses Rust's println instead.
#define panic(args...)                                                         \
  println(args);                                                               \
  raise(__panic_signal);                                                       \
  exit(__panic_signal);                                                        \
  __builtin_unreachable();
#endif