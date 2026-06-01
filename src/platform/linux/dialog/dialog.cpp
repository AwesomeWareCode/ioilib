#include "dialog.hpp"
#include "ioilib/window.hpp"
#include <cstring>

char absolute_fullback[2048] = "Not yet known at this stage! (use a debugger)";

static bool createdWindowOnce = false;

Dialog Dialog::create() {
  /*
   * If a dialog box is created before a window is built (not an invalid use
   * case) then we get a segfault from...?
   * ...and in addition to being not sure, this is a bug that affects BOTH the
   * Qt/GTK implementations.
   * SOMETHING in the Wayland initialization code is required for jumpstarting
   * things, clearly. What is it?
   * ...meh. Creating/deleting a window here is also not an invalid use case,
   * so... fuck it we'll just create it here.
   *
   * note that we also might panic inside WindowBuilder, so we have this guard
   * to make sure it doesn't loop infinitely.
   *
   * TODO(IOI_XD): Maybe find out how to fix this properly.
   */
  if (!createdWindowOnce) {
    createdWindowOnce = true;
    auto w = WindowBuilder().build("");
    delete w;
  }

  auto msg = Dialog();
  msg.mPrivate = nullptr;
  memset(absolute_fullback, 0, 255);
  strncpy(absolute_fullback, "Not yet known at this stage! (use a debugger)",
          254);

  static const std::array<DialogBoxPrivate *, 2> attemptedLibraries = {
      new QTUI(),
      new GTKUI(),
  };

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

void Dialog::show(std::string str) {
  memset(absolute_fullback, 0, 2048);
  strncpy(absolute_fullback, str.c_str(), 2048 - 1);

  this->mPrivate->show_window(str);
};

Dialog::~Dialog() { delete mPrivate; }
