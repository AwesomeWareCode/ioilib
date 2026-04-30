#pragma once

#include <array>
#include <csetjmp>
#include <string>

#include <csetjmp>
#include <ioilib/dialog.hpp>
#include <ioilib/utils/print.hpp>

class DialogBoxPrivate {
public:
  virtual bool load() = 0;
  virtual void show_window(std::string str) = 0;
  virtual ~DialogBoxPrivate() {};
};

class TerminalDialogBox : public DialogBoxPrivate {
public:
  bool load() override { return true; };
  void show_window(std::string str) override { println("{}", str.c_str()); };
};

class QTUI : public DialogBoxPrivate {
  class QTUIPrivate *mPrivate;

public:
  bool load() override;
  void show_window(std::string str) override;
  ~QTUI() override;
};

class GTKUI : public DialogBoxPrivate {
  class GTKUIPrivate *mPrivate;

public:
  bool load() override;
  void show_window(std::string str) override;
  ~GTKUI() override;
};

static const std::array<DialogBoxPrivate *, 2> attemptedLibraries = {
    new QTUI(),
    new GTKUI(),
};

extern char absolute_fullback[255];
