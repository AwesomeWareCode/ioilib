#include <ioilib/dialog.hpp>

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  return msg;
};

void Dialog::show(std::string str) {};

Dialog::~Dialog() {}
