#include "../window.hpp"
#include "ioilib/utils/print.hpp"
#include <csignal>
#include <cstdio>

void WaylandWindow::logger(const char *fmt, va_list args) {
  char buf[1024];
  vsnprintf(buf, 1024, fmt, args);

  // mesa warnings that i don't quite know how to ignore but i know we can.
  if (std::string(buf).contains("still attached")) {
    return;
  }

  panic("[WAYLAND] {}", buf);
  // panic("\033[1;33m[WAYLAND]\033[0m {}", buf);
};
