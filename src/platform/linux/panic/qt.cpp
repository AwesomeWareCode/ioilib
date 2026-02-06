#include "dispatcher.hpp"
#include <ioilib/utils/print.hpp>

#include <dlfcn.h>

bool QTUI::load() {
#define FUNC_LOAD(var, lib, name)                                              \
  if ((var = reinterpret_cast<typeof(var)>(dlsym(lib, #name))) == nullptr) {   \
    return false;                                                              \
  };

  mQtCore = dlopen("libQtCore.so", RTLD_LAZY);
  if (!mQtCore) {
    return false;
  }
  mQt6Widgets = dlopen("libQt6Widgets.so", RTLD_LAZY);
  if (!mQt6Widgets) {
    return false;
  }
  FUNC_LOAD(mConstructorQApplication, mQt6Widgets, _ZN12QApplicationC2ERiPPci);
  FUNC_LOAD(mConstructorQMainWindow, mQt6Widgets,
            _ZN11QMainWindowC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE)
  FUNC_LOAD(mConstructorQLabel, mQt6Widgets,
            _ZN6QLabelC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE);
  FUNC_LOAD(mConstructorQChar, mQtCore, _ZN5QCharC1Ec);

  FUNC_LOAD(mQApplicationExec, mQt6Widgets, _ZN12QApplication4execEv);
  FUNC_LOAD(mQMainWindowSetVisible, mQt6Widgets, _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mQLabelSetText, mQt6Widgets, _ZN6QLabel7setTextERK7QString);
  FUNC_LOAD(mQLabelSetTextFormat, mQt6Widgets,
            _ZN6QLabel13setTextFormatEN2Qt10TextFormatE);

  FUNC_LOAD(mQStringFromAscii, mQtCore, _ZN7QString8fromUtf8EPKci);
  FUNC_LOAD(mConstructorQString, mQtCore, _ZN7QStringC1EPK5QChar);

  return true;
}

void QTUI::show_window(std::string str) {
  println("{}", str.c_str());
  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  type *name = reinterpret_cast<type *>(malloc(sizeof(type)));                 \
  mConstructor##type(name, args);

  CPP_CONSTRUCTOR(QApplication, app, argc, argv, QT_VERSION | 0x01000000);
  CPP_CONSTRUCTOR(QMainWindow, window, nullptr, 0);
  CPP_CONSTRUCTOR(QLabel, label, dynamic_cast<QWidget *>(window), 0);

  QString st = mQStringFromAscii(str.data(), str.size());

  // mQLabelSetTextFormat(label, Qt::TextFormat::LogText);
  mQLabelSetText(label, reinterpret_cast<QString const &>(st));

  mQMainWindowSetVisible(reinterpret_cast<QMainWindow *>(window), true);

  mQApplicationExec(app);

  __builtin_unreachable();
};
