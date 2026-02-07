#include "dialog.hpp"

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  for (auto lib : attemptedLibraries) {
    if (lib->load()) {
      msg.mPrivate = lib;
      break;
    }
  }
  if (!msg.mPrivate) {
    msg.mPrivate = new TerminalDialogBox();
  }
  return msg;
};

void Dialog::show(std::string str) { this->mPrivate->show_window(str); };

Dialog::~Dialog() { delete mPrivate; }
