#include <ioilib/utils/format.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

typedef struct Formatter_t *Formatter;
Formatter curFormatter;

typedef union FormatterValue {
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
  void *o;
} FormatterValue;

enum class FormatterType {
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
  Ptr,
};

class FormatterArg {
public:
  FormatterType type;
  FormatterValue val;

  FormatterArg(FormatterType type, FormatterValue val)
      : type(type), val(val) {};
};

extern "C" Formatter __formatter_new();
extern "C" void __formatter_push(Formatter formatter, FormatterArg val);
extern "C" void __formatter_go_u(Formatter formatter, const char *fmt,
                                 size_t strlen, char *out, size_t outlen);
extern "C" void __formatter_go_w(Formatter formatter, const char16_t *fmt,
                                 size_t strlen, char16_t *out, size_t outlen);
extern "C" void __formatter_free(Formatter formatter);
template <> IOILIB_EXPORT void internal_formatter_push<bool>(bool v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Bool, {.a = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<int8_t>(int8_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int8, {.b = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<int16_t>(int16_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int16, {.c = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<int32_t>(int32_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int32, {.d = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<uint8_t>(uint8_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint8, {.e = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<uint16_t>(uint16_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint16, {.f = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<uint32_t>(uint32_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint32, {.g = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<char>(char v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Char, {.h = v}));
}
template <> IOILIB_EXPORT void internal_formatter_push<char *>(char *v) {
  __formatter_push(curFormatter,
                   FormatterArg(FormatterType::CharArray, {.i = v}));
}
template <> IOILIB_EXPORT void internal_formatter_push<int64_t>(int64_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int64, {.j = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<uint64_t>(uint64_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint64, {.k = v}));
};

template <> IOILIB_EXPORT void internal_formatter_push<void *>(void *v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Ptr, {.o = v}));
};

#ifdef __APPLE__
template <>
IOILIB_EXPORT void internal_formatter_push<unsigned long>(unsigned long v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint64, {.k = v}));
};
#endif

template <>
IOILIB_EXPORT void internal_formatter_push<const char *>(const char *v) {
  __formatter_push(curFormatter,
                   FormatterArg(FormatterType::CharArray, {.l = (char *)v}));
}

template <>
IOILIB_EXPORT void internal_formatter_push<const wchar_t *>(const wchar_t *v) {
  __formatter_push(curFormatter,
                   FormatterArg(FormatterType::CharArray, {.l = (char *)v}));
}

template <> IOILIB_EXPORT void internal_formatter_push<float>(float v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Float, {.m = v}));
};
template <> IOILIB_EXPORT void internal_formatter_push<double>(double v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Double, {.n = v}));
};

std::string internal_formatter_function(std::string fmt,
                                        std::function<void()> f) {
  curFormatter = __formatter_new();
  f();
  auto str_size = fmt.size() * 4;
  char *out = (char *)malloc(str_size);
  memset(out, 0, str_size);
  __formatter_go_u(curFormatter, fmt.c_str(), fmt.size(), out, str_size - 1);
  __formatter_free(curFormatter);
  std::string s = std::string(out);
  free(out);
  return s;
};
std::u16string internal_formatter_function_u16(std::u16string fmt,
                                               std::function<void()> f) {
  curFormatter = __formatter_new();
  f();
  auto str_size = fmt.size() * 4;
  char16_t *out = (char16_t *)malloc(str_size * sizeof(uint16_t));
  memset(out, 0, str_size * sizeof(uint16_t));
  __formatter_go_w(curFormatter, fmt.c_str(), fmt.size(), out, str_size - 1);
  __formatter_free(curFormatter);
  std::u16string s = std::u16string(out);
  free(out);
  return s;
}

template <typename T>
std::enable_if_t<std::is_enum_v<T>, T> internal_formatter_push(T t) {
  internal_formatter_push(static_cast<int>(t));
}
