#include "dispatcher.hpp"
#include <ioilib/utils/panic.hpp>
#include <ioilib/utils/print.hpp>
#include <signal.h>

void _____internal_ioilib_message_box_panic_func_____(std::string str) {
  bool windowShown = false;
  // for (auto lib : attemptedLibraries) {
  //   if (lib->load()) {
  //     lib->show_window(str);
  //     windowShown = true;
  //     break;
  //   }
  // }
  if (!windowShown) {
    println("{}", str.c_str());
  }

  raise(SIGTRAP);
  exit(SIGTRAP);
};
