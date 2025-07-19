#ifdef __linux__
#include "ioilib/utils/print.hpp"
#include "window.hpp"
#include <csignal>
#include <cstdio>

void WaylandWindow::logger(const char *fmt, va_list args) {
  char buf[1024];
  vsnprintf(buf, 1024, fmt, args);

  panic("\033[1;33m[WAYLAND]\033[0m {}", buf);
};
#endif