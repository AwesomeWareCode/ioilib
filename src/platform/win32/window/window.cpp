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
#include <dwmapi.h>

#define VK_USE_PLATFORM_WIN32_KHR
#include "../../../renderer/vulkan/vulkan_functions.h"

Win32Window::Win32Window(std::string title, WindowFlags flags, int width,
                         int height) {
  mTitle = title;
  mFlags = flags;
  mWidth = width;
  mHeight = height;

  GetModuleHandleEx(0, NULL, &mWndClass.hInstance);
  mWndClass.style = CS_OWNDC;
  mWndClass.lpfnWndProc = (WNDPROC)winProc;
  mWndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
  mWndClass.lpszClassName = "ioilib";

  // every window shares the one class, so it's only registered the first time.
  if (!RegisterClass(&mWndClass) &&
      GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
    panicWinError(__FILE__, __LINE__);
  }
  mCursor = mWndClass.hCursor;

  DWORD windowStyle = WS_CLIPCHILDREN | WS_CLIPSIBLINGS;
  DWORD exStyle = 0;

  if (flags.windowUndecorated) {
    windowStyle |= WS_POPUP;
  } else {
    windowStyle |= WS_OVERLAPPEDWINDOW;
    if (!flags.windowResizable) {
      windowStyle &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    }
  }
  if (flags.windowMinimized) {
    windowStyle |= WS_MINIMIZE;
  };
  if (flags.windowMaximized) {
    windowStyle |= WS_MAXIMIZE;
  };
  if (flags.windowTopmost) {
    exStyle |= WS_EX_TOPMOST;
  };
  if (flags.windowUnfocused) {
    exStyle |= WS_EX_NOACTIVATE;
  };
  mStyle = windowStyle;
  mExStyle = exStyle;

  // width/height are the size of the client area, but CreateWindowEx wants
  // the size of the whole window, decorations included.
  RECT rect = {0, 0, width, height};
  AdjustWindowRectEx(&rect, mStyle, FALSE, mExStyle);

  mHWND = CreateWindowEx(mExStyle,                     // window styles
                         mWndClass.lpszClassName,      // class name
                         title.c_str(),                // title
                         mStyle,                       // window style
                         CW_USEDEFAULT, CW_USEDEFAULT, // x and y
                         rect.right - rect.left,       // width and height
                         rect.bottom - rect.top,
                         NULL,                // Parent window
                         NULL,                // Menu
                         mWndClass.hInstance, // Instance handle
                         this                 // Additional application data
  );

  if (mHWND == NULL) {
    panicWinError(__FILE__, __LINE__);
  }

  if (flags.windowTransparent) {
    // have DWM blend the window using the framebuffer's alpha. the empty
    // region keeps it from actually blurring anything.
    HRGN region = CreateRectRgn(0, 0, -1, -1);
    DWM_BLURBEHIND bb = {};
    bb.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
    bb.hRgnBlur = region;
    bb.fEnable = TRUE;
    DwmEnableBlurBehindWindow(mHWND, &bb);
    DeleteObject(region);
  }

  if (!flags.windowHidden) {
    ShowWindow(mHWND, flags.windowUnfocused ? SW_SHOWNOACTIVATE : SW_SHOW);
  }

  const RAWINPUTDEVICE rid = {0x01, 0x02, 0, mHWND};

  if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
    panic("Failed to register raw input device");
  }

  mVkInst = vk_instantiate();
  if (!mVkInst) {
    println("[WARNING] Will be using OpenGL.");
    mHasVulkan = false;
  };

  if (mHasVulkan) {
    VkWin32SurfaceCreateInfoKHR createInfo{
        .sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
        .pNext = NULL,
        .flags = 0,
        .hinstance = mWndClass.hInstance,
        .hwnd = mHWND,
    };

    PFN_vkCreateWin32SurfaceKHR vkCreateWin32SurfaceKHR =
        (PFN_vkCreateWin32SurfaceKHR)vkGetInstanceProcAddr(
            mVkInst, "vkCreateWin32SurfaceKHR");

    VK_CMD(vkCreateWin32SurfaceKHR(mVkInst, &createInfo, NULL, &mVKSurface));
  }
};
Win32Window::~Win32Window() {
  if (IsWindow(mHWND)) {
    DestroyWindow(mHWND);
  }
  // fails harmlessly while other windows are still using the class.
  UnregisterClass(mWndClass.lpszClassName, mWndClass.hInstance);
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
VkInstance Win32Window::vk_instance() { return mVkInst; }
VkSurfaceKHR Win32Window::vk_surface() { return mVKSurface; }

void Win32Window::prepare() {
  MSG msg;
  while (PeekMessage(&msg, mHWND, 0, 0, PM_REMOVE)) {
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
