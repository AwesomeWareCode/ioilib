#pragma once

#include "ioilib/utils/export.hpp"
#include <ioilib/dialog.hpp>
#include <ioilib/gamepad.hpp>
#include <ioilib/renderer.hpp>
#include <ioilib/types.hpp>
#include <ioilib/window.hpp>

typedef GPUInfo *il_gpu_info;
typedef Window *il_window;
typedef Renderer *il_renderer;
typedef Vec2 *il_vec2;
typedef Image *il_image;
typedef Gamepad *il_gamepad;
typedef Vec2 *il_vec2;
typedef Vec3 *il_vec3;
typedef Vec4 *il_vec4;
typedef Color *il_color;
typedef Image *il_image;
typedef Texture *il_texture;
typedef Rectangle *il_rectangle;
typedef Font *il_font;
typedef Shader *il_shader;
typedef Renderer *il_renderer;
typedef Texture *il_texture;
typedef Shader *il_shader;
typedef Color *il_color;
typedef Image *il_image;
typedef Rectangle *il_rectangle;
typedef Renderer::TextureOptions *il_texture_options;
typedef Font *il_font;
typedef Vec2 *il_vec2;
typedef Renderer::PolygonDrawPoint *il_polygon_draw_point;
typedef Gamepad *il_gamepad;
typedef Dialog *il_dialog;

extern "C" {
IOILIB_EXPORT size_t IOILIB_LINKAGE il_gpu_info_get_idx(il_gpu_info v);
IOILIB_EXPORT void IOILIB_LINKAGE il_gpu_info_get_name(il_gpu_info v, char *buf);
IOILIB_EXPORT void IOILIB_LINKAGE il_gpu_info_drop(il_gpu_info v) ;
IOILIB_EXPORT il_dialog IOILIB_LINKAGE il_dialog_construct();
IOILIB_EXPORT void IOILIB_LINKAGE il_dialog_show(il_dialog d, const char *str) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_gamepad_name(il_gamepad g, char *buf) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_gamepad_is_button_pressed(il_gamepad g, GamepadButton button) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_gamepad_is_connected(il_gamepad g) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_gamepad_is_button_down(il_gamepad g, GamepadButton button) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_gamepad_is_button_released(il_gamepad g, GamepadButton button) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_gamepad_axis_movement(il_gamepad g, GamepadAxis axis) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_gamepad_set_vibration(il_gamepad g, float weak, float strong,
                              uint32_t ms) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_gamepad_drop(il_gamepad g) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_dialog_drop(il_dialog g) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_texture_drop(il_texture g) ;

IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_begin_rendering(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_end_rendering(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_begin_texture_render(il_renderer v, il_texture target) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_end_texture_render(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_set_shader(il_renderer v, il_shader shader) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_reset_shader(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_clear_background(il_renderer v, il_color color) ;
IOILIB_EXPORT int64_t IOILIB_LINKAGE il_renderer_fps(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_set_target_fps(il_renderer v, int64_t target) ;
IOILIB_EXPORT il_texture IOILIB_LINKAGE il_renderer_load_texture(il_renderer v, const char *filename) ;
IOILIB_EXPORT il_texture IOILIB_LINKAGE il_renderer_load_texture_from_image(il_renderer v, il_image image) ;
IOILIB_EXPORT il_texture IOILIB_LINKAGE il_renderer_load_texture_blank(il_renderer v, uint32_t width,
                                          uint32_t height) ;
IOILIB_EXPORT il_texture IOILIB_LINKAGE il_renderer_load_texture_blank_ex(il_renderer v, uint32_t width,
                                             uint32_t height, uint32_t length,
                                             TextureFormat format) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_update_texture(il_renderer v, il_texture t,
                                const uint8_t *data, size_t data_len) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_texture(il_renderer v, il_texture t, il_rectangle src,
                              il_rectangle dest, il_color tint) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_texture_opt(il_renderer v, il_texture_options options) ;
IOILIB_EXPORT size_t IOILIB_LINKAGE il_renderer_gpu_num(il_renderer v) ;
IOILIB_EXPORT il_shader IOILIB_LINKAGE il_renderer_default_shader(il_renderer v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_text(il_renderer v, il_font font, const char *text,
                           int32_t pos_x, int32_t pos_y, int32_t font_size,
                           il_color color) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_screenshot(il_renderer v, void (*func)(il_image)) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_line(il_renderer v, il_vec2 from, il_vec2 to,
                           il_color color) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_circle(il_renderer v, il_vec2 point, float radius,
                             il_color color) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_rectangle(il_renderer v, il_rectangle bounds,
                                il_color color) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_triangle(il_renderer v, il_vec2 point_a, il_vec2 point_b,
                               il_vec2 point_c, il_color color) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_draw_polygon(il_renderer v, il_polygon_draw_point *vecs,
                              size_t vecs_len, uint16_t *indices,
                              size_t indices_len) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_polygon_draw_point_drop(il_polygon_draw_point v);
IOILIB_EXPORT void IOILIB_LINKAGE il_renderer_drop(il_renderer v) ;
IOILIB_EXPORT il_vec2 IOILIB_LINKAGE il_vec2_construct(int32_t x, int32_t y) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec2_get_x(il_vec2 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec2_get_y(il_vec2 v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec2_set_x(il_vec2 v, float x) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec2_set_y(il_vec2 v, float y) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec2_drop(il_vec2 v) ;
IOILIB_EXPORT il_vec3 IOILIB_LINKAGE il_vec3_construct(int32_t x, int32_t y, int32_t z) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec3_get_x(il_vec3 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec3_get_y(il_vec3 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec3_get_z(il_vec3 v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec3_set_x(il_vec3 v, float x) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec3_set_y(il_vec3 v, float y) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec3_set_z(il_vec3 v, float z) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec3_drop(il_vec3 v) ;
IOILIB_EXPORT il_vec4 IOILIB_LINKAGE il_vec4_construct(int32_t x, int32_t y, int32_t z, int32_t w) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec4_get_x(il_vec4 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec4_get_y(il_vec4 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec4_get_z(il_vec4 v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_vec4_get_w(il_vec4 v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec4_set_x(il_vec4 v, float x) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec4_set_y(il_vec4 v, float y) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec4_set_z(il_vec4 v, float z) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec4_set_w(il_vec4 v, float w) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_vec4_drop(il_vec4 v) ;
IOILIB_EXPORT il_color IOILIB_LINKAGE il_color_from_rgb(int32_t r, int32_t g, int32_t b, int32_t a) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_color_get_r(il_color v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_color_get_g(il_color v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_color_get_b(il_color v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_color_get_a(il_color v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_color_set_r(il_color v, float r) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_color_set_g(il_color v, float g) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_color_set_b(il_color v, float b) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_color_set_a(il_color v, float a) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_color_drop(il_color v) ;
IOILIB_EXPORT il_rectangle IOILIB_LINKAGE il_rectangle_construct(int32_t x, int32_t y, int32_t width,
                                    int32_t height) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_rectangle_get_x(il_rectangle v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_rectangle_get_y(il_rectangle v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_rectangle_get_width(il_rectangle v) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_rectangle_get_height(il_rectangle v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_rectangle_set_x(il_rectangle v, float x) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_rectangle_set_y(il_rectangle v, float y) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_rectangle_set_width(il_rectangle v, float w) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_rectangle_set_height(il_rectangle v, float h) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_rectangle_drop(il_rectangle v) ;
IOILIB_EXPORT il_image IOILIB_LINKAGE il_image_from_file(const char *file) ;
IOILIB_EXPORT il_image IOILIB_LINKAGE il_image_from_mem(const uint8_t *data, size_t len, ImageFormat fmt) ;
IOILIB_EXPORT il_image IOILIB_LINKAGE il_image_from_raw(uint32_t width, uint32_t height, const uint8_t *data,
                           size_t len) ;
IOILIB_EXPORT il_image IOILIB_LINKAGE il_image_blank(uint32_t width, uint32_t height) ;
IOILIB_EXPORT uint32_t IOILIB_LINKAGE il_image_get_width(il_image ptr) ;
IOILIB_EXPORT uint32_t IOILIB_LINKAGE il_image_get_height(il_image ptr) ;
IOILIB_EXPORT uint8_t IOILIB_LINKAGE il_image_get_channels(il_image ptr) ;
IOILIB_EXPORT size_t IOILIB_LINKAGE il_image_get_channel_stride(il_image ptr) ;
IOILIB_EXPORT size_t IOILIB_LINKAGE il_image_get_width_stride(il_image ptr) ;
IOILIB_EXPORT size_t IOILIB_LINKAGE il_image_get_height_stride(il_image ptr) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_image_drop(il_image v) ;
IOILIB_EXPORT uint32_t IOILIB_LINKAGE il_texture_get_width(il_texture ptr) ;
IOILIB_EXPORT uint32_t IOILIB_LINKAGE il_texture_get_height(il_texture ptr) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_texture_set_filter(il_texture ptr, TextureFilter filter) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_texture_set_wrap(il_texture ptr, TextureWrap wrap) ;
IOILIB_EXPORT il_rectangle IOILIB_LINKAGE il_texture_bounding_box(il_texture ptr) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_texture_copy_texture(il_texture ptr, il_vec2 src, il_vec2 dest,
                             il_texture tx) ;
IOILIB_EXPORT il_image IOILIB_LINKAGE il_texture_to_image(il_texture ptr) ;
IOILIB_EXPORT float IOILIB_LINKAGE il_rectangle_get_y(il_rectangle v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_texture_options_drop(il_texture_options v) ;
IOILIB_EXPORT il_font IOILIB_LINKAGE il_font_from_file(const char *file) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_font_drop(il_font v) ;
IOILIB_EXPORT il_renderer IOILIB_LINKAGE il_window_get_renderer(il_window v, size_t n, Renderer::Type ty);
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_key_down(il_window v, KeyboardKey key);
IOILIB_EXPORT void IOILIB_LINKAGE il_window_drop(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_shader_drop(il_shader v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_prepare(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_finish(il_window v) ;
IOILIB_EXPORT il_vec2 IOILIB_LINKAGE il_window_position(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_position(il_window v, il_vec2 vc) ;
IOILIB_EXPORT int32_t IOILIB_LINKAGE il_window_width(il_window v) ;
IOILIB_EXPORT int32_t IOILIB_LINKAGE il_window_height(il_window v) ;
IOILIB_EXPORT WindowFlags IOILIB_LINKAGE il_window_flags(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_flags(il_window v, WindowFlags flags) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_should_close(il_window v) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_fullscreen(il_window v) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_hidden(il_window v) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_minimized(il_window v) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_maximized(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_toggle_fullscreen(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_toggle_borderless_windowed(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_maximize(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_minimize(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_restore(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_window_icon(il_window v, il_image img) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_window_title(il_window v, const char *title) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_window_min_size(il_window v, int32_t width, int32_t height) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_window_max_size(il_window v, int32_t width, int32_t height) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_window_size(il_window v, int32_t width, int32_t height) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_key_pressed(il_window v, KeyboardKey key) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_key_released(il_window v, KeyboardKey key) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_gamepads(il_window v, il_gamepad *gamepads) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_mouse_button_pressed(il_window v, MouseButton button) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_mouse_button_down(il_window v, MouseButton button) ;
IOILIB_EXPORT bool IOILIB_LINKAGE il_window_is_mouse_button_released(il_window v, MouseButton button) ;
IOILIB_EXPORT il_vec2 IOILIB_LINKAGE il_window_get_mouse_position(il_window v) ;
IOILIB_EXPORT il_vec2 IOILIB_LINKAGE il_window_get_mouse_delta(il_window v) ;
IOILIB_EXPORT il_vec2 IOILIB_LINKAGE il_window_get_mouse_wheel_move(il_window v) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_set_mouse_cursor(il_window v, MouseCursor cursor) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_take_screenshot(il_window v, const char *file_name) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_open_url(il_window v, const char *url) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_get_gpus(il_window v, il_gpu_info *gpus) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_get_key_name(il_window v, KeyboardKey key, char *buf) ;
IOILIB_EXPORT void IOILIB_LINKAGE il_window_loop(il_window v, void (*func)()) ;
IOILIB_EXPORT il_window IOILIB_LINKAGE il_window_build(WindowFlags flags, uint32_t width, uint32_t height,
                          const char *title);
IOILIB_EXPORT Window::Backend IOILIB_LINKAGE il_window_backend(il_window v);
}
