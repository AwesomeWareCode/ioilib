#pragma once

#include <string>

/*
 * A message box meant for displaying a singular message.
 *
 * This opts to create a native message box, calling as little of our own code
 * as possible, because this is used in the panic function and when handling
 * crashes. On Linux, that means loading in Qt/GTK at runtime based on whatever
 * the user has installed, since it doesn't have a real native UI.
 */
class DialogBox {
  class DialogBoxPrivate *mPrivate;

public:
  ~DialogBox();

  /* create the message box */
  static DialogBox create();

  /* show the message box */
  void show(std::string str);
};
