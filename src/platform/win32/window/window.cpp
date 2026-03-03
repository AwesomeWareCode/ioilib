#include "../../../renderer/vulkan/vulkan.hpp"
#include <cassert>
#include <cstddef>

#include "ioilib/window.hpp"
#include "window.hpp"
#include <errhandlingapi.h>
#include <ioilib/utils/panic.hpp>
#include <ioilib/utils/print.hpp>
#include <libloaderapi.h>
#include <string>
#include <vulkan/vulkan_win32.h>
#include <windows.h>
#include <winuser.h>

#define VK_USE_PLATFORM_WIN32_KHR
#include "../../../renderer/vulkan/vulkan_functions.h"

Win32Window::Win32Window(std::string title, WindowFlags flags, int width,
                         int height) {
  mTitle = title;
  mFlags = flags;
  mWidth = width;
  mHeight = height;

  SetWindowLongPtr(mHWND, 0, (LONG_PTR)this);

  GetModuleHandleEx(0, NULL, &mWndClass.hInstance);
  mWndClass.lpfnWndProc = winProc;
  mWndClass.lpszClassName = "ioilib";

  RegisterClass(&mWndClass);

  DWORD windowStyle = WS_OVERLAPPEDWINDOW;

  // if (!flags.borderlessWindowedMode) {
  //   windowStyle |= WS_OVERLAPPEDWINDOW;
  // }
  if (flags.vsyncHint) {
  };
  if (flags.fullscreenMode) {
  };
  if (flags.windowResizable) {
    windowStyle |= WS_MAXIMIZEBOX;
    windowStyle |= WS_MINIMIZEBOX;
  };
  if (flags.windowUndecorated) {
    windowStyle |= ~WS_BORDER;
  };
  if (!flags.windowHidden) {
    windowStyle |= WS_VISIBLE;
  };
  if (flags.windowMinimized) {
    windowStyle |= WS_MINIMIZE;
  };
  if (flags.windowMaximized) {
    windowStyle |= WS_MAXIMIZE;
  };
  if (flags.windowUnfocused) {
  };
  if (flags.windowTopmost) {
  };

  mHWND = CreateWindowEx(0,                            // window styles
                         mWndClass.lpszClassName,      // class name
                         title.c_str(),                // title
                         windowStyle,                  // window style
                         CW_USEDEFAULT, CW_USEDEFAULT, // x and y
                         width, height,                // width and height
                         NULL,                         // Parent window
                         NULL,                         // Menu
                         mWndClass.hInstance,          // Instance handle
                         this // Additional application data
  );

  if (mHWND == NULL) {
    panicWinError(__FILE__, __LINE__);
  }

  ShowWindow(mHWND, true);

  const RAWINPUTDEVICE rid = {0x01, 0x02, 0, mHWND};

  if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
    panic("Failed to register raw input device");
  }

  // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif
#ifdef IOILIB_DEBUG
  mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
  mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
  if(!mVkInstanceHolder) {
      vulkanMissing:
      panic("Vulkan Library (vulkan-1.dll) not found. Note that OpenGL is not supported.\n\nWeird fun tip, though: the drivers that ship with Linux generally support Vulkan on older GPUs going back to 2015 or even 2012 in some cases ;)");
  }
  auto inst = instance_holder_get_instance(mVkInstanceHolder);
  if (!load_vulkan_functions(inst)) {
      goto vulkanMissing;
  };

  VkWin32SurfaceCreateInfoKHR createInfo{
      .sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .hinstance = mWndClass.hInstance,
      .hwnd = mHWND,
  };

  PFN_vkCreateWin32SurfaceKHR vkCreateWin32SurfaceKHR =
      (PFN_vkCreateWin32SurfaceKHR)vkGetInstanceProcAddr(
          inst, "vkCreateWin32SurfaceKHR");

  VK_CMD(vkCreateWin32SurfaceKHR(inst, &createInfo, NULL, &mVKSurface));
};
Win32Window::~Win32Window() {
  UnregisterClass(mWndClass.lpszClassName, mWndClass.hInstance);
  free((void *)mWndClass.lpszClassName);
};

void Win32Window::panicWinError(const char *file, int line) {
  DWORD err = GetLastError();
  if (!err) {
    panic("no error");
  }

  LPSTR messageBuffer = nullptr;

  // Ask Win32 to give us the string version of that message ID.
  // The parameters we pass in, tell Win32 to create the buffer that holds the
  // message for us (because we don't yet know how long the message string
  // will be).
  size_t size = FormatMessageA(
      FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
          FORMAT_MESSAGE_IGNORE_INSERTS,
      NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
      (LPSTR)&messageBuffer, 0, NULL);

  // Copy the error message into a std::string.
  std::string message(messageBuffer, size);

  // Free the Win32's string's buffer.
  LocalFree(messageBuffer);

  panic("error at {}:{} - {}", file, line, message.c_str());
}

int Win32Window::width() { return mWidth; }
int Win32Window::height() { return mHeight; }
WindowFlags Win32Window::flags() { return mFlags; }
void Win32Window::set_flags(WindowFlags flags) { mFlags = flags; }
bool Win32Window::should_close() { return !mRunning; }

// vkb::Instance Win32Window::vkb() { return mVKBInst; }
VkInstance Win32Window::vk_instance() {
  return instance_holder_get_instance(this->mVkInstanceHolder);
}
VkSurfaceKHR Win32Window::vk_surface() { return mVKSurface; }

void Win32Window::prepare() {
  MSG msg;
  if (PeekMessageW(&msg, mHWND, 0, 0, PM_REMOVE)) {
    TranslateMessage(&msg);
    DispatchMessage(&msg);
  }
  this->gamepad_state_update();
}
void Win32Window::finish() {
  this->reset_state_map();

  UpdateWindow(mHWND);
}

Window *WindowBuilder::build(std::string title) {
  auto win = new Win32Window(title, mFlags, mWidth, mHeight);
  win->internal_gamepad_setup();
  return win;
}
