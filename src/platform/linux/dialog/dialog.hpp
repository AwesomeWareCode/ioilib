#pragma once

#include <array>
#include <string>

#include <ioilib/dialog.hpp>
#include <ioilib/utils/print.hpp>

#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMessageBox>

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
  void *mQt6Core = nullptr;
  void *mQt6Widgets = nullptr;

  QApplication *mQApplication = nullptr;
  QMessageBox *mQMessageBox = nullptr;

  const char *(*mQVersion)();
  void (*mConstructorQApplication)(QApplication *, int &, char **,
                                   int) = nullptr;
  void (*mConstructorQMessageBox)(QMessageBox *, QWidget *) = nullptr;

  void (*mDestructorQApplication)(QApplication *) = nullptr;
  void (*mDestructorQMessageBox)(QMessageBox *) = nullptr;

  QString (*mQStringFromUtf8)(QByteArrayView arr) = nullptr;

  void (*mQApplicationExec)(QApplication *) = nullptr;
  void (*mQWidgetSetVisible)(QWidget *, bool) = nullptr;

  void (*mQMessageBoxSetText)(QMessageBox *, QString const &) = nullptr;
  void (*mQWidgetSetLayout)(QWidget *, QLayout *);

  void (*mQWidgetSetFixedSize)(QWidget *, int x, int y) = nullptr;
  void (*mQWidgetSetSizePolicy)(QWidget *, QSizePolicy::Policy);

  void (*mQSetFrameRect)(QFrame *, QRect const &) = nullptr;

public:
  bool load() override;
  void show_window(std::string str) override;
  ~QTUI() override;
};

// class GTKUI : public DialogBoxPrivate {
// public:
//   bool load() override;
//   void show_window(std::string str) override;
//   ~GTKUI() override {};
// };

static const std::array<DialogBoxPrivate *, 1> attemptedLibraries = {
    new QTUI(),
    // new GTKUI(),
};
