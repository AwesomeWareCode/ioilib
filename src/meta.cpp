// this file controls code that gets executed on runtime, using
// - constructor/destructor in clang
// - DllMain on windows

#include "text/hairetsu.h"
#include <cstdio>
#ifdef WIN32
#include <windows.h>
#endif

#ifndef WIN32
__attribute__((constructor(101)))
#endif
void constructor(void) {
  printf("init\n");
  ha_try_initialize();
};

#ifndef WIN32
__attribute__((destructor(101)))
#endif
void destructor(void) {
  printf("deinit\n");
  ha_try_shutdown();
}

#ifdef WIN32
bool WINAPI DllMain(HINSTANCE hinstDLL, // handle to DLL module
                    DWORD fdwReason,    // reason for calling function
                    LPVOID lpvReserved) // reserved
{
  // Perform actions based on the reason for calling.
  switch (fdwReason) {
  case DLL_PROCESS_ATTACH:
    constructor();
    break;

  case DLL_THREAD_ATTACH:
    break;

  case DLL_THREAD_DETACH:
    destructor();
    break;

  case DLL_PROCESS_DETACH:

    if (lpvReserved != nullptr) {
      break; // do not do cleanup if process termination scenario
    }

    // Perform any necessary cleanup.
    break;
  }
  return TRUE; // Successful DLL_PROCESS_ATTACH.
}
#endif
