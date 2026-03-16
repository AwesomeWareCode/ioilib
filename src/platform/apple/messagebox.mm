#include <AppKit/AppKit.h>
#include <ioilib/dialog.hpp>

Dialog Dialog::create() {
  auto msg = Dialog();
  msg.mPrivate = nullptr;
  return msg;
};

void Dialog::show(std::string str) {
  @autoreleasepool {
    NSAlert *alert = [[[NSAlert alloc] init] autorelease];
    [alert setMessageText:[NSString stringWithUTF8String:str.c_str()]];
    [alert runModal];
  }
};

Dialog::~Dialog() {}
