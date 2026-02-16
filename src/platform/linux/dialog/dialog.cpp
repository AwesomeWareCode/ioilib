#include "dialog.hpp"

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;

  /* don't attempt to use any of the gui dialog boxes if we can't find a GUI */
  auto env = std::string(getenv("XDG_SESSION_TYPE"));
  if (!env.empty() && env != "tty") {
    for (auto lib : attemptedLibraries) {
      if (lib->load()) {
        msg.mPrivate = lib;
        break;
      }
    }
  }
  if (!msg.mPrivate) {
    msg.mPrivate = new TerminalDialogBox();
  }
  return msg;
};

void Dialog::show(std::string str) { this->mPrivate->show_window(str); };

Dialog::~Dialog() { delete mPrivate; }
