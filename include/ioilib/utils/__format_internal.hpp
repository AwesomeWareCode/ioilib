#include <cstddef>
#include <cstdint>

#pragma once

// Internal formatter. Do not use.
typedef struct __formatter_t *__formatter;

// Union that represents a valid argument to format.
// This is internal, do not use it.
typedef union __format_val {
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
} __format_val;

// Class that represents a valid argument to format.
// This is internal, do not use it.
class __format_arg {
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
  __format_val val;

  __format_arg(enum type type, __format_val val) : type(type), val(val) {};

public:
  // this is the only time you will catch me using function overloading.
  static __format_arg from(int8_t v) {
    return __format_arg(type::Int8, {.b = v});
  };
  static __format_arg from(int16_t v) {
    return __format_arg(type::Int16, {.c = v});
  };
  static __format_arg from(int32_t v) {
    return __format_arg(type::Int32, {.d = v});
  };
  static __format_arg from(uint8_t v) {
    return __format_arg(type::Uint8, {.e = v});
  };
  static __format_arg from(uint16_t v) {
    return __format_arg(type::Uint16, {.f = v});
  };
  static __format_arg from(uint32_t v) {
    return __format_arg(type::Uint32, {.g = v});
  };
  static __format_arg from(char v) {
    return __format_arg(type::Char, {.h = v});
  }
  static __format_arg from(char *v) {
    return __format_arg(type::CharArray, {.i = v});
  }
  static __format_arg from(int64_t v) {
    return __format_arg(type::Int64, {.j = v});
  };
  static __format_arg from(uint64_t v) {
    return __format_arg(type::Uint64, {.k = v});
  };

  static __format_arg from(const char *v) {
    return __format_arg(type::CharArray, {.l = (char *)v});
  }

  static __format_arg from(float v) {
    return __format_arg(type::Float, {.m = v});
  };
  static __format_arg from(double v) {
    return __format_arg(type::Double, {.n = v});
  };
};

extern "C" __formatter __formatter_new();
extern "C" void __formatter_push(__formatter formatter, __format_arg val);
extern "C" void __formatter_go_u(__formatter formatter, const char *fmt,
                                 size_t strlen, char *out, size_t outlen);
extern "C" void __formatter_go_w(__formatter formatter, const char16_t *fmt,
                                 size_t strlen, char16_t *out, size_t outlen);
extern "C" void __formatter_free(__formatter formatter);

template <typename T> __format_arg format_arg(__formatter formatter, T t) {
  __format_arg h = __format_arg::from(t);
  __formatter_push(formatter, h);
  return h;
}
