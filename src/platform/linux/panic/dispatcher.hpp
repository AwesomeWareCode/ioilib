#pragma once
#include <array>
#include <string>

#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMessageBox>

class UILibrary {
public:
  virtual bool load() = 0;
  virtual void show_window(std::string str) = 0;
};

class QTUI : public UILibrary {
  void *mQtCore = nullptr;
  void *mQt6Core = nullptr;
  void *mQt6Widgets = nullptr;

  const char *(*mQVersion)();
  void (*mConstructorQApplication)(QApplication *, int &, char **,
                                   int) = nullptr;
  void (*mConstructorQMainWindow)(QMainWindow *, void *, long) = nullptr;
  void (*mConstructorQWidget)(QWidget *, QWidget *,
                              QFlags<Qt::WindowType>) = nullptr;
  void (*mConstructorQMessageBox)(QMessageBox *, QWidget *) = nullptr;
  void (*mConstructorQByteArray)(QByteArray *, const char *) = nullptr;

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
};

static const std::array<UILibrary *, 1> attemptedLibraries = {
    new QTUI(),
};
