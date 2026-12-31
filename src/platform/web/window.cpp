#include "window.hpp"
#include "ioilib/utils/export.hpp"
#include "ioilib/window.hpp"
#include <vector>

#include "../../renderer/wgpu/wgpu.hpp"

WebWindow::WebWindow(std::string title, WindowFlags flags, int width,
                     int height)
    : mFlags(flags), mWidth(width), mHeight(height) {
  emscripten_set_canvas_size(width, height);
  emscripten_set_window_title(title.c_str());
};
WebWindow::~WebWindow() {
  if (mContext > 0) {
    emscripten_webgl_destroy_context(mContext);
  }
};

void WebWindow::prepare() {};
void WebWindow::finish() {};
int WebWindow::width() { return mWidth; };
int WebWindow::height() { return mHeight; };
WindowFlags WebWindow::flags() { return WindowFlags(); };
void WebWindow::set_flags(WindowFlags flags) {};
bool WebWindow::should_close() { return false; };
bool WebWindow::is_fullscreen() { return false; };
bool WebWindow::is_hidden() { return false; };
bool WebWindow::is_minimized() { return false; };
bool WebWindow::is_maximized() { return false; };
void WebWindow::toggle_fullscreen() {};
void WebWindow::toggle_borderless_windowed() {};
void WebWindow::maximize() {};
void WebWindow::minimize() {};
void WebWindow::restore() {};
void WebWindow::set_window_icon(Image image) {};
void WebWindow::set_window_title(std::string title) {
  emscripten_set_window_title(title.c_str());
};
void WebWindow::set_window_min_size(int width, int height) {};
void WebWindow::set_window_max_size(int width, int height) {};
void WebWindow::set_window_size(int width, int height) {
  emscripten_set_canvas_size(width, height);
};
Vec2 WebWindow::position() { return Vec2(0, 0); };
void WebWindow::set_position(Vec2 pos) {};
Vec2 WebWindow::get_mouse_position() { return Vec2(0, 0); };
Vec2 WebWindow::get_mouse_delta() { return Vec2(0, 0); };
Vec2 WebWindow::get_mouse_wheel_move() { return Vec2(0, 0); };
void WebWindow::set_mouse_cursor(MouseCursor cursor) {};

void WebWindow::take_screenshot(std::string fileName) {};
void WebWindow::open_url(std::string url) {};

bool WebWindow::is_key_pressed(KeyboardKey key) { return false; };
bool WebWindow::is_key_down(KeyboardKey key) { return false; };
bool WebWindow::is_key_released(KeyboardKey key) { return false; };
bool WebWindow::is_mouse_button_pressed(MouseButton button) { return false; };
bool WebWindow::is_mouse_button_down(MouseButton button) { return false; };
bool WebWindow::is_mouse_button_released(MouseButton button) { return false; };

bool WebWindow::gl_setup() {
  EmscriptenWebGLContextAttributes attrs;
  emscripten_webgl_init_context_attributes(&attrs);

  attrs.majorVersion = 2;
  attrs.minorVersion = 0;

  mContext = emscripten_webgl_create_context("#canvas", &attrs);
  if (mContext <= 0) {
    printf("emscripten_webgl_create_context failed: %d\n", (int)mContext);
    return false;
  }

  emscripten_webgl_make_context_current(mContext);

  return true;
};
void WebWindow::gl_swap_buffers() {
  /*
   * I could be wrong but it's reading like Emscripten doesn't "do" swap
   * buffers? Like this just happens implicitly on each loop iteration.
   * So this is a no-op.
   */
};
void WebWindow::gl_make_current() {
  emscripten_webgl_make_context_current(mContext);
};
Window *WindowBuilder::build(std::string title) {
  auto win = new WebWindow(title, mFlags, mWidth, mHeight);
  win->internal_gamepad_setup();

  printf("win: %p\n", win);
  return win;
}

std::vector<GPUInfo> WebWindow::get_gpus() { return std::vector<GPUInfo>(); };
Renderer *WebWindow::get_renderer(size_t idx, Renderer::Type ty) {
  return (Renderer *)new WGPURenderer(mWidth, mHeight);

#if 0
  bool avail = true;
  return (Renderer *)new GLRenderer(this, &avail);
#endif
};

void WebWindow::loop(void (*func)()) {
  printf("emscripten loop starting\n");
  emscripten_set_main_loop(func, 0, true);
}
