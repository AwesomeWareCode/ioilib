#include <ioilib/renderer.hpp>

typedef Renderer *il_renderer;
typedef Texture *il_texture;
typedef Shader *il_shader;
typedef Color *il_color;
typedef Image *il_image;
typedef Rectangle *il_rectangle;
typedef Renderer::TextureOptions *il_texture_options;
typedef Font *il_font;

extern "C" {
void il_renderer_begin_rendering(il_renderer v) { v->begin_rendering(); };
void il_renderer_end_rendering(il_renderer v) { v->end_rendering(); };
void il_renderer_begin_texture_render(il_renderer v, il_texture target) {
  v->begin_texture_render(target);
};
void il_renderer_end_texture_render(il_renderer v) { v->end_texture_render(); };
void il_renderer_set_shader(il_renderer v, il_shader shader) {
  v->set_shader(shader);
};
void il_renderer_reset_shader(il_renderer v) { v->reset_shader(); };
void il_renderer_clear_background(il_renderer v, il_color color) {
  v->clear_background(*color);
};
int64_t il_renderer_fps(il_renderer v) { return v->fps(); };
void il_renderer_set_target_fps(il_renderer v, int64_t target) {
  return v->set_target_fps(target);
};
il_texture il_renderer_load_texture(il_renderer v, const char *filename) {
  return v->load_texture(filename);
};
il_texture il_renderer_load_texture_from_image(il_renderer v, il_image image) {
  return v->load_texture_from_image(*image);
};
il_texture il_renderer_load_texture_blank(il_renderer v, uint32_t width,
                                          uint32_t height) {
  return v->load_texture_blank(width, height);
};
il_texture il_renderer_load_texture_blank_ex(il_renderer v, uint32_t width,
                                             uint32_t height, uint32_t length,
                                             TextureFormat format) {
  return v->load_texture_blank_ex(width, height, length, format);
};
void il_renderer_update_texture(il_renderer v, il_texture t,
                                const uint8_t *data, size_t data_len) {
  return v->update_texture(t, std::vector<uint8_t>(data, data + data_len));
};
void il_renderer_draw_texture(il_renderer v, il_texture t, il_rectangle src,
                              il_rectangle dest, il_color tint) {
  v->draw_texture(t, *src, *dest, *tint);
};
void il_renderer_draw_texture_opt(il_renderer v, il_texture_options options) {
  v->draw_texture_opt(*options);
};
size_t il_renderer_gpu_num(il_renderer v) { return v->gpu_num(); };
il_shader il_renderer_default_shader(il_renderer v) {
  return v->default_shader();
};
void il_renderer_draw_text(il_renderer v, il_font font, const char *text,
                           int32_t pos_x, int32_t pos_y, int32_t font_size,
                           il_color color) {
  v->draw_text(font, text, pos_x, pos_y, font_size, *color);
};
void il_renderer_screenshot(il_renderer v, void (*func)(il_image)) {
  v->screenshot(func);
};
void il_renderer_drop(il_renderer v) { delete v; }
}
