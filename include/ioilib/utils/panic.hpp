#include <string>

void _____internal_ioilib_message_box_panic_func_____(std::string str);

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
