#ifdef __linux__
#include "../window.hpp"
#include "ioilib/utils/print.hpp"
#include <csignal>
#include <cstdio>

void WaylandWindow::logger(const char *fmt, va_list args) {
  char buf[1024];
  vsnprintf(buf, 1024, fmt, args);

  println("\033[1;33m[WAYLAND]\033[0m {}", buf);
  // panic("\033[1;33m[WAYLAND]\033[0m {}", buf);
};
#endif