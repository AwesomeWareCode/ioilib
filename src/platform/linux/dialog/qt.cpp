#include "dialog.hpp"

#include <dlfcn.h>
#include <ioilib/utils/print.hpp>
#include <memory.h>

const char qt_version_tag = '\0';
extern "C" void _Z9qt_assertPKcS0_i(char const *, char const *,
                                    int b) noexcept {
  printf("%d\n", b);
}

std::mutex gFuncMutex;

void (*gQArrayDataDeallocate)(QArrayData *data, qsizetype objectSize,
                              qsizetype alignment) = nullptr;

extern "C" void
_ZN10QArrayData10deallocateEPS_xx(QArrayData *data, qsizetype objectSize,
                                  qsizetype alignment) noexcept {
  gFuncMutex.lock();
  if (!gQArrayDataDeallocate) {
    gQArrayDataDeallocate(data, objectSize, alignment);
  }
  gFuncMutex.unlock();
}

bool QTUI::load() {
#define FUNC_LOAD(var, lib, name)                                              \
  if ((var = reinterpret_cast<typeof(var)>(dlsym(lib, #name))) == nullptr) {   \
    println("{} not found, skipping.", #name);                                 \
    return false;                                                              \
  };

  mQt6Core = dlopen("libQt6Core.so", RTLD_LAZY);
  if (!mQt6Core) {
    println("libQt6Core.so not found");
    return false;
  }

  mQt6Widgets = dlopen("libQt6Widgets.so", RTLD_LAZY);
  if (!mQt6Widgets) {
    println("libQt6Widgets.so not found");
    return false;
  }

  /* global functions that we need to have "defined" to make C++ happy */
  gFuncMutex.lock();
  FUNC_LOAD(gQArrayDataDeallocate, mQt6Core, _ZN10QArrayData10deallocateEPS_xx);
  gFuncMutex.unlock();

  FUNC_LOAD(mConstructorQApplication, mQt6Widgets, _ZN12QApplicationC2ERiPPci);
  FUNC_LOAD(mConstructorQMessageBox, mQt6Widgets, _ZN11QMessageBoxC2EP7QWidget);

  FUNC_LOAD(mDestructorQApplication, mQt6Widgets, _ZN12QApplicationD0Ev);
  FUNC_LOAD(mDestructorQMessageBox, mQt6Widgets, _ZN11QMessageBoxD0Ev);

  FUNC_LOAD(mQApplicationExec, mQt6Widgets, _ZN12QApplication4execEv);
  FUNC_LOAD(mQWidgetSetVisible, mQt6Widgets, _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mQMessageBoxSetText, mQt6Widgets,
            _ZN11QMessageBox7setTextERK7QString);

  FUNC_LOAD(mQWidgetSetLayout, mQt6Widgets, _ZN7QWidget9setLayoutEP7QLayout);

  FUNC_LOAD(mQStringFromUtf8, mQt6Core, _ZN7QString8fromUtf8E14QByteArrayView);
  FUNC_LOAD(mQSetFrameRect, mQt6Widgets, _ZN6QFrame12setFrameRectERK5QRect);
  FUNC_LOAD(mQWidgetSetFixedSize, mQt6Widgets, _ZN7QWidget12setFixedSizeEii);
  FUNC_LOAD(mQWidgetSetSizePolicy, mQt6Widgets,
            _ZN7QWidget13setSizePolicyE11QSizePolicy);

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  name = (type *)(malloc(sizeof(type)));                                       \
  mConstructor##type(name, args);

  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

  CPP_CONSTRUCTOR(QApplication, mQApplication, argc, argv,
                  QT_VERSION | 0x01000000);
  CPP_CONSTRUCTOR(QMessageBox, mQMessageBox, nullptr);

#undef CPP_CONSTRUCTOR

  return true;
}

void QTUI::show_window(std::string str) {
  mQMessageBoxSetText(mQMessageBox,
                      mQStringFromUtf8(QByteArrayView(str.data(), str.size())));
  mQWidgetSetVisible(mQMessageBox, true);

  mQApplicationExec(mQApplication);
};

QTUI::~QTUI() {
#define CPP_DESTRUCTOR(type, name) mDestructor##type(name);

  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

  CPP_DESTRUCTOR(QApplication, mQApplication);
  CPP_DESTRUCTOR(QMessageBox, mQMessageBox);

#undef CPP_CONSTRUCTOR

  dlclose(mQt6Core);
  dlclose(mQt6Widgets);
}
