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

namespace __il_format_detail {

template <> void push_to_formatter<int8_t>(int8_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int8, {.b = v}));
};
template <> void push_to_formatter<int16_t>(int16_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int16, {.c = v}));
};
template <> void push_to_formatter<int32_t>(int32_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int32, {.d = v}));
};
template <> void push_to_formatter<uint8_t>(uint8_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint8, {.e = v}));
};
template <> void push_to_formatter<uint16_t>(uint16_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint16, {.f = v}));
};
template <> void push_to_formatter<uint32_t>(uint32_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint32, {.g = v}));
};
template <> void push_to_formatter<char>(char v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Char, {.h = v}));
}
template <> void push_to_formatter<char *>(char *v) {
  __formatter_push(curFormatter,
                   FormatterArg(FormatterType::CharArray, {.i = v}));
}
template <> void push_to_formatter<int64_t>(int64_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Int64, {.j = v}));
};
template <> void push_to_formatter<uint64_t>(uint64_t v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Uint64, {.k = v}));
};

template <> void push_to_formatter<const char *>(const char *v) {
  __formatter_push(curFormatter,
                   FormatterArg(FormatterType::CharArray, {.l = (char *)v}));
}

template <> void push_to_formatter<float>(float v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Float, {.m = v}));
};
template <> void push_to_formatter<double>(double v) {
  __formatter_push(curFormatter, FormatterArg(FormatterType::Double, {.n = v}));
};
void formatter_start() { curFormatter = __formatter_new(); };

std::string formatter_end(const std::string fmt) {
  auto st = fmt.c_str();
  char *out = (char *)malloc(255);
  memset(out, 0, 255);
  __formatter_go_u(curFormatter, st, fmt.size(), out, 255);
  __formatter_free(curFormatter);
  return std::string(out);
};

template <typename... Args> std::u16string format(const std::u16string fmt) {
  auto st = fmt.c_str();
  char16_t *out = (char16_t *)malloc(255 * sizeof(uint16_t));
  memset(out, 0, 255 * sizeof(uint16_t));
  __formatter_go_w(curFormatter, st, fmt.size(), out, 255);
  __formatter_free(curFormatter);
  return std::u16string(out);
};

} // namespace __il_format_detail
