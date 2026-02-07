#include <ioilib/dialog.hpp>
#include <windows.h>

/* We don't actually need to "create" a MessageBox on Windows since that's all
 * handled in one function in the show function. that we would on linux, so
 * the impl is blank here. */
Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  return msg;
};

void Dialog::show(std::string str) {
  MessageBoxW(NULL, std::wstring(str.begin(), str.end()).c_str(), NULL, MB_OK);
};

Dialog::~Dialog() {}
