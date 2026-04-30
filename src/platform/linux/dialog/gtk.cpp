#include "dialog.hpp"
#include <dlfcn.h>

#include <gtk/gtk.h>

class GTKUIPrivate {
  void *mGTK = nullptr;
  class GTKUIPrivate *mPrivate = nullptr;

  bool (*m_gtk_init_check)(int *argc, char ***argv);
  GtkWidget *(*m_gtk_message_dialog_new)(GtkWindow *parent, int flags, int type,
                                         int buttons,
                                         const char *message_format,
                                         ...) = nullptr;
  int (*m_gtk_dialog_run)(GtkDialog *dialog) = nullptr;
  void (*m_gtk_widget_destroy)(GtkWidget *widget) = nullptr;

  GTKUIPrivate() {}
  ~GTKUIPrivate() {
    if (mGTK) {
      dlclose(mGTK);
    }
  }

  friend class GTKUI;
};

static void handler(int sig, siginfo_t *si, void *unused) {
  printf("Got a segfault trying to call create a GTKUI for the message box "
         "(why? how? Do you have a working GTK installation?), "
         "but the error would have been: \"%s\"\n",
         absolute_fullback);

  struct sigaction sa;
  sa.sa_flags = SA_SIGINFO;
  sigemptyset(&sa.sa_mask);
  sa.sa_sigaction = NULL;
  sigaction(SIGSEGV, &sa, NULL);
}

bool GTKUI::load() {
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

  mPrivate = new GTKUIPrivate();

  mPrivate->mGTK = dlopen("libgtk-3.so", RTLD_LAZY);
  if (!mPrivate->mGTK) {
    return false;
  }

  FUNC_LOAD(mPrivate->m_gtk_init_check, mPrivate->mGTK, gtk_init_check);
  FUNC_LOAD(mPrivate->m_gtk_message_dialog_new, mPrivate->mGTK,
            gtk_message_dialog_new);
  FUNC_LOAD(mPrivate->m_gtk_dialog_run, mPrivate->mGTK, gtk_dialog_run);
  FUNC_LOAD(mPrivate->m_gtk_widget_destroy, mPrivate->mGTK, gtk_widget_destroy);

  return mPrivate->m_gtk_init_check(0, NULL);
}

void GTKUI::show_window(std::string str) {
  GtkWidget *dialog = mPrivate->m_gtk_message_dialog_new(
      nullptr, GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR,
      GTK_BUTTONS_CLOSE, "%s", str.c_str());
  mPrivate->m_gtk_dialog_run((GtkDialog *)(dialog));
  mPrivate->m_gtk_widget_destroy(dialog);
}

GTKUI::~GTKUI() { delete mPrivate; }
