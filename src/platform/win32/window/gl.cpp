#include "window.hpp"
static std::string winError() {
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

  return message;
}

bool Win32Window::gl_setup() {
  PIXELFORMATDESCRIPTOR pfd;
  int pf;

  mGLLib = LoadLibrary("opengl32.dll");
  if (!mGLLib) {
    println("opengl32.dll not found");
    return false;
  }

  memset(&pfd, 0, sizeof(pfd));
  pfd.nSize = sizeof(pfd);
  pfd.nVersion = 1;
  pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER |
                PFD_SUPPORT_COMPOSITION;
  pfd.iPixelType = PFD_TYPE_RGBA;
  pfd.cDepthBits = 24;
  pfd.cColorBits = 32;
  // transparent windows are blended by DWM using this.
  pfd.cAlphaBits = 8;

  mHDC = GetDC(mHWND);
  if (!mHDC) {
    println("GetDC failure! {}", winError().c_str());
    return false;
  }

  pf = ChoosePixelFormat(mHDC, &pfd);
  SetPixelFormat(mHDC, pf, &pfd);

#ifdef WIN32
#define typeof decltype
#endif

#define WINGLFUNC(x)                                                           \
  x = (typeof(x))GetProcAddress(mGLLib, #x);                                   \
  if (!x) {                                                                 \
    println(#x " not found!");                                                 \
    return false;                                                              \
  }

  WINGLFUNC(wglCreateContext);
  WINGLFUNC(wglMakeCurrent);
  WINGLFUNC(wglDeleteContext);
  WINGLFUNC(wglGetProcAddress);

  mGLRC = wglCreateContext(mHDC);
  if (!mGLRC) {
    println("mGLRC failure! {}", winError().c_str());
    return false;
  }

  wglMakeCurrent(mHDC, mGLRC);

  println("win32 opengl setup succeeded");

  return true;
}


void Win32Window::gl_swap_buffers() { SwapBuffers(mHDC); };
void Win32Window::gl_make_current() { this->wglMakeCurrent(mHDC, mGLRC); };
