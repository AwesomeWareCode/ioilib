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

bool GTKUI::load() {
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
