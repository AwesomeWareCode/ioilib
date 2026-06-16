#include <ioilib/window.hpp>

typedef GPUInfo *il_gpu_info;
typedef Window *il_window;
typedef Renderer *il_renderer;
typedef Vec2 *il_vec2;
typedef Image *il_image;
typedef Gamepad *il_gamepad;

extern "C" {
size_t il_gpu_info_get_idx(il_gpu_info v) { return v->idx; }

void il_gpu_info_get_name(il_gpu_info v, char *buf) {
  snprintf(buf, 255, "%s", v->name.c_str());
}

void il_gpu_info_drop(il_gpu_info v) { delete v; }

void il_window_drop(il_window v) { delete v; }

il_renderer il_window_get_renderer(il_window v, size_t n) {
  return v->get_renderer(n);
};
void il_window_prepare(il_window v) { v->prepare(); };
void il_window_finish(il_window v) { v->finish(); };
il_vec2 il_window_position(il_window v) { return new Vec2(v->position()); };
void il_window_set_position(il_window v, il_vec2 vc) { v->set_position(*vc); };
int32_t il_window_width(il_window v) { return v->width(); };
int32_t il_window_height(il_window v) { return v->height(); };
WindowFlags il_window_flags(il_window v) { return v->flags(); };
void il_window_set_flags(il_window v, WindowFlags flags) {
  v->set_flags(flags);
};
bool il_window_should_close(il_window v) { return v->should_close(); };
bool il_window_is_fullscreen(il_window v) { return v->is_fullscreen(); };
bool il_window_is_hidden(il_window v) { return v->is_hidden(); };
bool il_window_is_minimized(il_window v) { return v->is_minimized(); };
bool il_window_is_maximized(il_window v) { return v->is_maximized(); };
void il_window_toggle_fullscreen(il_window v) { v->toggle_fullscreen(); };
void il_window_toggle_borderless_windowed(il_window v) {
  v->toggle_borderless_windowed();
};
void il_window_maximize(il_window v) { v->maximize(); };
void il_window_minimize(il_window v) { v->minimize(); };
void il_window_restore(il_window v) { v->restore(); };
void il_window_set_window_icon(il_window v, il_image img) {
  v->set_window_icon(*img);
};
void il_window_set_window_title(il_window v, const char *title) {
  v->set_window_title(title);
};
void il_window_set_window_min_size(il_window v, int32_t width, int32_t height) {
  v->set_window_min_size(width, height);
};
void il_window_set_window_max_size(il_window v, int32_t width, int32_t height) {
  v->set_window_max_size(width, height);
};
void il_window_set_window_size(il_window v, int32_t width, int32_t height) {
  v->set_window_size(width, height);
};
bool il_window_is_key_pressed(il_window v, KeyboardKey key) {
  return v->is_key_pressed(key);
}
bool il_window_is_key_down(il_window v, KeyboardKey key) {
  return v->is_key_down(key);
};
bool il_window_is_key_released(il_window v, KeyboardKey key) {
  return v->is_key_released(key);
};
void il_window_gamepads(il_window v, il_gamepad *gamepads) {
  auto g = v->gamepads();
  int i = 0;
  for (auto gamepad : g) {
    gamepads[i] = gamepad;
    if (++i >= 255) {
      break;
    }
  }
};
bool il_window_is_mouse_button_pressed(il_window v, MouseButton button) {
  return v->is_mouse_button_pressed(button);
};
bool il_window_is_mouse_button_down(il_window v, MouseButton button) {
  return v->is_mouse_button_down(button);
};
bool il_window_is_mouse_button_released(il_window v, MouseButton button) {
  return v->is_mouse_button_released(button);
};
il_vec2 il_window_get_mouse_position(il_window v) {
  return new Vec2(v->get_mouse_position());
};
il_vec2 il_window_get_mouse_delta(il_window v) {
  return new Vec2(v->get_mouse_delta());
};
il_vec2 il_window_get_mouse_wheel_move(il_window v) {
  return new Vec2(v->get_mouse_wheel_move());
};
void il_window_set_mouse_cursor(il_window v, MouseCursor cursor) {
  v->set_mouse_cursor(cursor);
};
void il_window_take_screenshot(il_window v, const char *file_name) {
  v->take_screenshot(file_name);
};
void il_window_open_url(il_window v, const char *url) { v->open_url(url); };
void il_window_get_gpus(il_window v, il_gpu_info *gpus) {
  auto g = v->get_gpus();
  int i = 0;
  for (auto gpu : g) {
    gpus[i] = new GPUInfo(gpu);
    if (++i >= 255) {
      break;
    }
  }
};
void il_window_get_key_name(il_window v, KeyboardKey key, char *buf) {
  snprintf(buf, 255, "%s", v->get_key_name(key).c_str());
};
void il_window_loop(il_window v, void (*func)()) { v->loop(func); };
il_window il_window_build(WindowFlags flags, uint32_t width, uint32_t height,
                          const char *title) {
  auto win = WindowBuilder::init().width(width).height(height).build(title);
  win->set_flags(flags);
  return win;
}

Window::Backend il_window_backend(il_window v) { return v->backend(); }
}
