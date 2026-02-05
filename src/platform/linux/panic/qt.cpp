#include "dispatcher.hpp"
#include "ioilib/utils/print.hpp"

#include <dlfcn.h>
#include <iostream>

// #include <QApplication>

bool QTUI::load() {
#define FUNC_LOAD(var, lib, name)                                              \
  if ((var = reinterpret_cast<typeof(var)>(dlsym(lib, #name))) == nullptr) {   \
    return false;                                                              \
  };

  mQtCore = dlopen("libQtCore.so", RTLD_LAZY | RTLD_NOW);
  if (!mQtCore) {
    return false;
  }
  mQt6Widgets = dlopen("libQt6Widgets.so", RTLD_LAZY | RTLD_NOW);
  if (!mQt6Widgets) {
    return false;
  }
  FUNC_LOAD(mConstructorQApplication, mQt6Widgets, _ZN12QApplicationC2ERiPPci);
  FUNC_LOAD(mQApplicationExec, mQt6Widgets, _ZN12QApplication4execEv);
  FUNC_LOAD(mConstructorQMainWindow, mQt6Widgets,
            _ZN11QMainWindowC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE)
  FUNC_LOAD(mQMainWindowSetVisible, mQt6Widgets, _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mConstructorQLabel, mQt6Widgets,
            _ZN6QLabelC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE);
  FUNC_LOAD(mQLabelSetText, mQt6Widgets, _ZN6QLabel7setTextERK7QString);
  FUNC_LOAD(mQStringFromUTF8, mQtCore, _ZN7QString8fromUtf8EPKci);

  //_ZN6QLabel7setTextERK7QString

  return true;
}

void QTUI::show_window(std::string str) {
  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  type *name = reinterpret_cast<type *>(malloc(sizeof(type)));                 \
  mConstructor##type(name, args);

  CPP_CONSTRUCTOR(QApplication, app, argc, argv, QT_VERSION | 0x01000000);
  CPP_CONSTRUCTOR(QMainWindow, window, nullptr, 0);
  CPP_CONSTRUCTOR(QLabel, label, reinterpret_cast<QWidget *>(window), 0);

  char *st = (char *)malloc(str.size() * sizeof(char));
  strncpy(st, str.c_str(), str.size() * sizeof(char));
  println("{}", st);

  QString string = mQStringFromUTF8(st, -1);

  mQMainWindowSetVisible(window, true);

  mQLabelSetText(label, string);

  mQApplicationExec(app);

  __builtin_unreachable();
};
