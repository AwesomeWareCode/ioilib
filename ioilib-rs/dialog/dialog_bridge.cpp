#include <ioilib/dialog.hpp>

typedef Dialog *il_dialog;

extern "C" {
il_dialog il_dialog_construct() { return new Dialog(Dialog::create()); };

void il_dialog_show(il_dialog d, const char *str) { d->show(str); }

void il_dialog_drop(il_dialog d) { delete d; }
}
