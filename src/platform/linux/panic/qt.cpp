#include "dispatcher.hpp"

#include <csignal>
#include <cstdint>
#include <dlfcn.h>
#include <memory.h>
#include <string.h>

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
  FUNC_LOAD(mConstructorQMessageBox, mQt6Widgets, _ZN11QMessageBoxC2EP7QWidget);
  FUNC_LOAD(mConstructorQChar, mQtCore, _ZN5QCharC1Ec);
  FUNC_LOAD(mConstructorQWidget, mQt6Widgets,
            _ZN7QWidgetC1EPS_6QFlagsIN2Qt10WindowTypeEE);

  FUNC_LOAD(mQApplicationExec, mQt6Widgets, _ZN12QApplication4execEv);
  FUNC_LOAD(mQWidgetSetVisible, mQt6Widgets, _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mQMessageBoxSetText, mQt6Widgets,
            _ZN11QMessageBox7setTextERK7QString);

  FUNC_LOAD(mQWidgetSetLayout, mQt6Widgets, _ZN7QWidget9setLayoutEP7QLayout);

  FUNC_LOAD(mQStringFromUtf8, mQtCore, _ZN7QString8fromUtf8EPKci);
  FUNC_LOAD(mConstructorQString, mQtCore, _ZN7QStringC1EPK5QChar);
  FUNC_LOAD(mQSetFrameRect, mQt6Widgets, _ZN6QFrame12setFrameRectERK5QRect);
  FUNC_LOAD(mQWidgetSetFixedSize, mQt6Widgets, _ZN7QWidget12setFixedSizeEii);
  FUNC_LOAD(mQWidgetSetSizePolicy, mQt6Widgets,
            _ZN7QWidget13setSizePolicyE11QSizePolicy);
  return true;
}

void QTUI::show_window(std::string str) {
  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  type *name = (type *)(malloc(sizeof(type)));                                 \
  mConstructor##type(name, args);

  CPP_CONSTRUCTOR(QApplication, app, argc, argv, QT_VERSION | 0x01000000);
  CPP_CONSTRUCTOR(QMessageBox, messageBox, nullptr);

  /*
   * For reasons beyond my comprehension, QString is not QString. Instead, the
   * setText function actually expects this struct. I have no idea why, but it's
   * one of those situations where I've been at this for 8+ hours so I don't
   * care. Look, we'll put zero padding corresponding to the size so that if the
   * signature ever drastically changes then worst case scenario the message box
   * will be blank.
   */
  struct qStringExpected {
    void *vtable_ptr;
    ushort *ptr;
    size_t size;
  };

  qStringExpected *st =
      reinterpret_cast<qStringExpected *>(calloc(1, sizeof(QString) * 2));
  QString stReal = mQStringFromUtf8(str.data(), str.size());
  memcpy((void *)st, &stReal, sizeof(stReal));

  auto data_ptr = stReal.data_ptr();
  st->vtable_ptr = nullptr;
  st->ptr = data_ptr->data;
  st->size = data_ptr->size;

  mQWidgetSetSizePolicy(dynamic_cast<QWidget *>(messageBox),
                        QSizePolicy::Policy::Maximum);

  mQMessageBoxSetText(messageBox, reinterpret_cast<QString const &>(*st));
  mQWidgetSetVisible(dynamic_cast<QWidget *>(messageBox), true);

  mQApplicationExec(app);

  raise(SIGTRAP);

  __builtin_unreachable();
};
