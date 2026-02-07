#include <ioilib/messagebox.hpp>
#include <windows.h>

/* We don't actually need to "create" a MessageBox on Windows since that's all
 * handled in one function in the show function. that we would on linux, so the
 * impl is blank here. */
DialogBox DialogBox::create() {
  auto msg = DialogBox();
  msg.mPrivate = nullptr;
  return msg;
};

void DialogBox::show(std::string str) {
  MessageBoxW(NULL, std::wstring(str.begin(), str.end()).c_str(), NULL, MB_OK);
};
