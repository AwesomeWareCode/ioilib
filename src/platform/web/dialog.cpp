#include "ioilib/utils/print.hpp"
#include <ioilib/dialog.hpp>

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  return msg;
};

void Dialog::show(std::string str) { printf("%s\n", str.c_str()); };

Dialog::~Dialog() {}
