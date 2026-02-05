#pragma once
#include <array>
#include <string>

#include <Qt/QtCore>
#include <Qt/QtGui>

class UILibrary {
public:
  virtual bool load() = 0;
  virtual void show_window(std::string str) = 0;
};

class QTUI : public UILibrary {
  void *mQtCore = nullptr;
  void *mQt6Widgets = nullptr;

  void (*mConstructorQApplication)(QApplication *, int &, char **,
                                   int) = nullptr;
  void (*mConstructorQMainWindow)(QMainWindow *, void *, long) = nullptr;
  void (*mConstructorQLabel)(QLabel *, QWidget *, QFlags<Qt::WindowType>);
  QString (*mQStringFromUTF8)(const char *, long long);

  void (*mQApplicationExec)(QApplication *) = nullptr;
  void (*mQMainWindowSetVisible)(QMainWindow *, bool) = nullptr;
  void (*mQLabelSetText)(QLabel *, QString const &) = nullptr;

public:
  bool load() override;
  void show_window(std::string str) override;
};

static const std::array<UILibrary *, 1> attemptedLibraries = {
    new QTUI(),
};
