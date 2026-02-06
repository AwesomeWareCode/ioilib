#include "dispatcher.hpp"

#include <csignal>
#include <dlfcn.h>
#include <memory.h>
#include <string.h>

const char qt_version_tag = '\0';
extern "C" void _Z9qt_assertPKcS0_i(char const *, char const *, int) noexcept {}

#include <ioilib/utils/print.hpp>

bool QTUI::load() {
#define FUNC_LOAD(var, lib, name)                                              \
  if ((var = reinterpret_cast<typeof(var)>(dlsym(lib, #name))) == nullptr) {   \
    println("{} not found, skipping.", #name);                                 \
    return false;                                                              \
  };

  mQtCore = dlopen("libQt6Core.so", RTLD_LAZY);
  if (!mQtCore) {
    println("libQt6Core.so not found");
    return false;
  }

  mQt6Widgets = dlopen("libQt6Widgets.so", RTLD_LAZY);
  if (!mQt6Widgets) {
    println("libQt6Widgets.so not found");
    return false;
  }

  // FUNC_LOAD(mQVersion, mQtCore, qVersion);
  // println("{}", mQVersion());

  FUNC_LOAD(mConstructorQApplication, mQt6Widgets, _ZN12QApplicationC2ERiPPci);
  FUNC_LOAD(mConstructorQMainWindow, mQt6Widgets,
            _ZN11QMainWindowC1EP7QWidget6QFlagsIN2Qt10WindowTypeEE)
  FUNC_LOAD(mConstructorQMessageBox, mQt6Widgets, _ZN11QMessageBoxC2EP7QWidget);
  FUNC_LOAD(mConstructorQWidget, mQt6Widgets,
            _ZN7QWidgetC1EPS_6QFlagsIN2Qt10WindowTypeEE);

  FUNC_LOAD(mQApplicationExec, mQt6Widgets, _ZN12QApplication4execEv);
  FUNC_LOAD(mQWidgetSetVisible, mQt6Widgets, _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mQMessageBoxSetText, mQt6Widgets,
            _ZN11QMessageBox7setTextERK7QString);

  FUNC_LOAD(mQWidgetSetLayout, mQt6Widgets, _ZN7QWidget9setLayoutEP7QLayout);

  FUNC_LOAD(mQStringFromUtf8, mQtCore, _ZN7QString8fromUtf8E14QByteArrayView);
  FUNC_LOAD(mQSetFrameRect, mQt6Widgets, _ZN6QFrame12setFrameRectERK5QRect);
  FUNC_LOAD(mQWidgetSetFixedSize, mQt6Widgets, _ZN7QWidget12setFixedSizeEii);
  FUNC_LOAD(mQWidgetSetSizePolicy, mQt6Widgets,
            _ZN7QWidget13setSizePolicyE11QSizePolicy);
  return true;
}

void QTUI::show_window(std::string str) {

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  type *name = (type *)(malloc(sizeof(type)));                                 \
  mConstructor##type(name, args);

  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

  CPP_CONSTRUCTOR(QApplication, app, argc, argv, QT_VERSION | 0x01000000);
  CPP_CONSTRUCTOR(QMessageBox, messageBox, nullptr);

  QString st = mQStringFromUtf8(QByteArrayView(str.data(), str.size()));
  mQMessageBoxSetText(messageBox, st);
  mQWidgetSetVisible(messageBox, true);

  mQApplicationExec(app);

  raise(SIGTRAP);

  __builtin_unreachable();
};
