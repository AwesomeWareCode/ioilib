#include <cassert>
#include <cstddef>
// #include <minwindef.h>
#include "../../../renderer/vulkan/vulkan.hpp"

#include "ioilib/utils/print.hpp"
#include "ioilib/window.hpp"
#include "window.hpp"
#include <errhandlingapi.h>
#include <libloaderapi.h>
#include <string>
#include <vulkan/vulkan_win32.h>
#include <windows.h>
#include <winuser.h>

#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>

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

  if (!flags.borderlessWindowedMode) {
    windowStyle |= WS_OVERLAPPEDWINDOW;
  }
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
  if (flags.windowAlwaysRun) {
  };
  if (flags.windowTransparent) {
  };
  if (flags.windowHighDPI) {
  };
  if (flags.windowMousePassthrough) {
  };

  if (flags.MSAA4XHint) {
  };
  if (flags.interlacedHint) {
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
  // make the vulkan instance, with basic debug features
  mVKBInst = vkb::InstanceBuilder()
                 .set_app_name(title.c_str())
                 .request_validation_layers(ENABLE_VALIDATION)
#ifdef IOILIB_DEBUG
                 .use_default_debug_messenger()
#endif
                 .require_api_version(1, 0, 0)
                 .build()
                 .value();

  VkWin32SurfaceCreateInfoKHR createInfo{
      .sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
      .pNext = NULL,
      .flags = 0,
      .hinstance = mWndClass.hInstance,
      .hwnd = mHWND,
  };

  VK_CMD(vkCreateWin32SurfaceKHR(mVKBInst.instance, &createInfo, NULL,
                                 &mVKSurface));
};
Win32Window::~Win32Window() {
  free((void *)mWndClass.lpszClassName);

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

vkb::Instance Win32Window::vkb() { return mVKBInst; }
VkInstance Win32Window::vk_instance() { return mVKBInst.instance; }
VkSurfaceKHR Win32Window::vk_surface() { return mVKSurface; }

void Win32Window::prepare() {
  MSG msg;
  if (PeekMessageW(&msg, mHWND, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
  }
}
void Win32Window::finish() {
  std::vector<unsigned int> toRemove;
  for (auto key : mKeyStateMap) {
      if (key.second == BITWISE_BUTTON_READY_REMOVE) {
          toRemove.push_back(key.first);
      }
      else {
          mKeyStateMap.insert_or_assign(key.first,
              key.second ^ !BITWISE_BUTTON_PRESSED);
      }
  }
  for (auto key : toRemove) {
      auto it = mKeyStateMap.find(key);
      mKeyStateMap.erase(it, std::next(it));
  }


  // for each button in the mouse map, reset the bitmask, but preserve
  // BITWISE_BUTTON_DOWN if it's set.
  for (auto mouse : mMouseButtonMap) {
      uint8_t bitMask = 0;
      if ((mMouseButtonMap[mouse] & BITWISE_BUTTON_DOWN) == BITWISE_BUTTON_DOWN) {
          bitMask |= BITWISE_BUTTON_DOWN;
      }
      mMouseButtonMap[mouse] = bitMask;
  }

  UpdateWindow(mHWND);
}

Renderer *Win32Window::get_renderer(size_t idx) {
  auto r = new VulkanRenderer(this);
  r->init(idx);
  return r;
};

Window *WindowBuilder::build(std::string title) {
  return new Win32Window(title, mFlags, mWidth, mHeight);
}