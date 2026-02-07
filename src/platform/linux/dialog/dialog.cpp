#include "dialog.hpp"

DialogBox DialogBox::create() {
  auto msg = DialogBox();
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

void DialogBox::show(std::string str) { this->mPrivate->show_window(str); };

DialogBox::~DialogBox() { delete mPrivate; }
