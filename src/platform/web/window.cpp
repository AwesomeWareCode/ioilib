#include "window.hpp"
#include "../../renderer/opengl/opengl.hpp"
#include "ioilib/utils/export.hpp"
#include "ioilib/window.hpp"
#include <vector>

IOILIB_JS_IMPORT(iljs_window_setup)
void iljs_window_setup(const char *name, int width, int height);

WebWindow::WebWindow(std::string title, WindowFlags flags, int width,
                     int height)
    : mFlags(flags), mWidth(width), mHeight(height) {
  iljs_window_setup(title.c_str(), width, height);
};
WebWindow::~WebWindow() {};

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
void WebWindow::set_window_title(std::string title) {};
void WebWindow::set_window_min_size(int width, int height) {};
void WebWindow::set_window_max_size(int width, int height) {};
void WebWindow::set_window_size(int width, int height) {};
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

bool WebWindow::gl_setup() { return true; };
void WebWindow::gl_swap_buffers() {};
void WebWindow::gl_make_current() {};
Window *WindowBuilder::build(std::string title) {
  auto win = new WebWindow(title, mFlags, mWidth, mHeight);
  win->internal_gamepad_setup();
  return win;
}

std::vector<GPUInfo> WebWindow::get_gpus() { return std::vector<GPUInfo>(); };
Renderer *WebWindow::get_renderer(size_t idx, Renderer::Type ty) {
  bool avail = true;
  return new GLRenderer(this, &avail);
};

static void (*mainLoop)();

IOILIB_JS_IMPORT(iljs_kickoff_loop) void iljs_kickoff_loop();
__attribute__((export_name("iljs_do_loop"))) void iljs_do_loop() {
  mainLoop();
};

void WebWindow::loop(void (*func)()) {
  mainLoop = func;
  iljs_kickoff_loop();
}
