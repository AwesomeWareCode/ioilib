// #include "QtCore/qbytearrayview.h"
#include "dialog.hpp"
#include <csetjmp>

#define OPAQUE_TYPE(x, num)                                                    \
  class x {                                                                    \
    uint8_t padding[num];                                                      \
  };

OPAQUE_TYPE(QApplication, 16)
OPAQUE_TYPE(QArrayData, 16)
OPAQUE_TYPE(QMessageBox, 40)
OPAQUE_TYPE(QString, 24)
OPAQUE_TYPE(QWidget, 40)

class QByteArrayView {
  size_t m_size;
  const char *m_data;

public:
  QByteArrayView(char *data, size_t size) : m_size(size), m_data(data) {};
};

#include <dlfcn.h>
#include <ioilib/utils/print.hpp>
#include <memory.h>
#include <mutex>

const char qt_version_tag = '\0';
extern "C" void _Z9qt_assertPKcS0_i(char const *, char const *,
                                    int b) noexcept {
  printf("%d\n", b);
}

std::mutex gFuncMutex;

void (*gQArrayDataDeallocate)(QArrayData *data, size_t objectSize,
                              size_t alignment) = nullptr;

class QTUIPrivate {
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
  void (*mQWidgetSetLayout)(QWidget *, class QLayout *) = nullptr;

  QTUIPrivate() {}
  ~QTUIPrivate() {
    dlclose(mQt6Core);
    dlclose(mQt6Widgets);
  }

  friend class QTUI;
};

extern "C" void _ZN10QArrayData10deallocateEPS_xx(QArrayData *data,
                                                  size_t objectSize,
                                                  size_t alignment) noexcept {
  gFuncMutex.lock();
  if (!gQArrayDataDeallocate) {
    gQArrayDataDeallocate(data, objectSize, alignment);
  }
  gFuncMutex.unlock();
}

static void handler(int sig, siginfo_t *si, void *unused) {
  printf("Got a segfault trying to call create a QTUI for the message box "
         "(why? how? Do you have a working Qt6 installation?), "
         "but the error would have been: \"%s\"\n",
         absolute_fullback);

  struct sigaction sa;
  sa.sa_flags = SA_SIGINFO;
  sigemptyset(&sa.sa_mask);
  sa.sa_sigaction = NULL;
  sigaction(SIGSEGV, &sa, NULL);
}

bool QTUI::load() {
  struct sigaction sa;
  sa.sa_flags = SA_SIGINFO;
  sigemptyset(&sa.sa_mask);
  sa.sa_sigaction = handler;
  sigaction(SIGSEGV, &sa, NULL);

#define FUNC_LOAD(var, lib, name)                                              \
  if ((var = reinterpret_cast<typeof(var)>(dlsym(lib, #name))) == nullptr) {   \
    println("{} not found, skipping.", #name);                                 \
    return false;                                                              \
  };

  mPrivate = new QTUIPrivate();

  mPrivate->mQt6Core = dlopen("libQt6Core.so", RTLD_LAZY);
  if (!mPrivate->mQt6Core) {
    println("libQt6Core.so not found");
    return false;
  }

  mPrivate->mQt6Widgets = dlopen("libQt6Widgets.so", RTLD_LAZY);
  if (!mPrivate->mQt6Widgets) {
    println("libQt6Widgets.so not found");
    return false;
  }

  /* global functions that we need to have "defined" to make C++ happy */
  gFuncMutex.lock();
  FUNC_LOAD(gQArrayDataDeallocate, mPrivate->mQt6Core,
            _ZN10QArrayData10deallocateEPS_xx);
  gFuncMutex.unlock();

  FUNC_LOAD(mPrivate->mConstructorQApplication, mPrivate->mQt6Widgets,
            _ZN12QApplicationC2ERiPPci);
  FUNC_LOAD(mPrivate->mConstructorQMessageBox, mPrivate->mQt6Widgets,
            _ZN11QMessageBoxC2EP7QWidget);

  FUNC_LOAD(mPrivate->mDestructorQApplication, mPrivate->mQt6Widgets,
            _ZN12QApplicationD0Ev);
  FUNC_LOAD(mPrivate->mDestructorQMessageBox, mPrivate->mQt6Widgets,
            _ZN11QMessageBoxD0Ev);

  FUNC_LOAD(mPrivate->mQApplicationExec, mPrivate->mQt6Widgets,
            _ZN12QApplication4execEv);
  FUNC_LOAD(mPrivate->mQWidgetSetVisible, mPrivate->mQt6Widgets,
            _ZN7QWidget10setVisibleEb)
  FUNC_LOAD(mPrivate->mQMessageBoxSetText, mPrivate->mQt6Widgets,
            _ZN11QMessageBox7setTextERK7QString);

  FUNC_LOAD(mPrivate->mQWidgetSetLayout, mPrivate->mQt6Widgets,
            _ZN7QWidget9setLayoutEP7QLayout);

  FUNC_LOAD(mPrivate->mQStringFromUtf8, mPrivate->mQt6Core,
            _ZN7QString8fromUtf8E14QByteArrayView);

#define CPP_CONSTRUCTOR(type, name, args...)                                   \
  name = (type *)(malloc(sizeof(type)));                                       \
  mPrivate->mConstructor##type(name, args);

  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

  CPP_CONSTRUCTOR(QApplication, mPrivate->mQApplication, argc, argv,
                  ((6 << 16) | (10 << 8) | (1)) | 0x01000000);
  CPP_CONSTRUCTOR(QMessageBox, mPrivate->mQMessageBox, nullptr);

#undef CPP_CONSTRUCTOR

  return true;
}

void QTUI::show_window(std::string str) {
  mPrivate->mQMessageBoxSetText(
      mPrivate->mQMessageBox,
      mPrivate->mQStringFromUtf8(QByteArrayView(str.data(), str.size())));
  mPrivate->mQWidgetSetVisible((QWidget *)mPrivate->mQMessageBox, true);

  mPrivate->mQApplicationExec(mPrivate->mQApplication);
};

QTUI::~QTUI() {
#define CPP_DESTRUCTOR(type, name) mPrivate->mDestructor##type(name);

  int argc = 1;
  char *argv[] = {(char *)"Error", 0};

  CPP_DESTRUCTOR(QApplication, mPrivate->mQApplication);
  CPP_DESTRUCTOR(QMessageBox, mPrivate->mQMessageBox);

#undef CPP_CONSTRUCTOR
  delete mPrivate;
}
