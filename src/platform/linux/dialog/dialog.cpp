#include "dialog.hpp"
#include <cstring>

char absolute_fullback[255];

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  memset(absolute_fullback, 0, 255);

  return msg;
};

void Dialog::show(std::string str) {
  strncpy(absolute_fullback, str.c_str(), 254);

  /* don't attempt to use any of the gui dialog boxes if we can't find a GUI */
  auto env = std::string(getenv("XDG_SESSION_TYPE"));
  if (!env.empty() && env != "tty") {
    for (auto lib : attemptedLibraries) {
      if (lib->load()) {
        mPrivate = lib;
        break;
      }
    }
  }
  if (!mPrivate) {
    mPrivate = new TerminalDialogBox();
  }

  this->mPrivate->show_window(str);
};

Dialog::~Dialog() { delete mPrivate; }
