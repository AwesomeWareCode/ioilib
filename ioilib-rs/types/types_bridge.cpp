#include <ioilib/types.hpp>
#include <stdint.h>

typedef Vec2 *il_vec2;
typedef Vec3 *il_vec3;
typedef Vec4 *il_vec4;
typedef Color *il_color;
typedef Image *il_image;
typedef Texture *il_texture;
typedef Rectangle *il_rectangle;
typedef Font *il_font;
typedef Shader *il_shader;

extern "C" {
il_vec2 il_vec2_construct(int32_t x, int32_t y) { return new Vec2(x, y); };
float il_vec2_get_x(il_vec2 v) { return v->x; };
float il_vec2_get_y(il_vec2 v) { return v->y; };
void il_vec2_set_x(il_vec2 v, float x) { v->x = x; };
void il_vec2_set_y(il_vec2 v, float y) { v->y = y; };
void il_vec2_drop(il_vec2 v) { delete v; };
il_vec3 il_vec3_construct(int32_t x, int32_t y, int32_t z) {
  return new Vec3(x, y, z);
};
float il_vec3_get_x(il_vec3 v) { return v->x; };
float il_vec3_get_y(il_vec3 v) { return v->y; };
float il_vec3_get_z(il_vec3 v) { return v->z; };
void il_vec3_set_x(il_vec3 v, float x) { v->x = x; };
void il_vec3_set_y(il_vec3 v, float y) { v->y = y; };
void il_vec3_set_z(il_vec3 v, float z) { v->z = z; };
void il_vec3_drop(il_vec3 v) { delete v; };
il_vec4 il_vec4_construct(int32_t x, int32_t y, int32_t z, int32_t w) {
    return new Vec4(x,y,z,w);
};
float il_vec4_get_x(il_vec4 v) { return v->x; };
float il_vec4_get_y(il_vec4 v) { return v->y; };
float il_vec4_get_z(il_vec4 v) { return v->z; };
float il_vec4_get_w(il_vec4 v) { return v->w; };
void il_vec4_set_x(il_vec4 v, float x) { v->x = x; };
void il_vec4_set_y(il_vec4 v, float y) { v->y = y; };
void il_vec4_set_z(il_vec4 v, float z) { v->z = z; };
void il_vec4_set_w(il_vec4 v, float w) { v->w = w; };
void il_vec4_drop(il_vec4 v) { delete v; };
il_color il_color_from_rgb(int32_t r, int32_t g, int32_t b, int32_t a) {
  return new Color(Color::from_rgb(r, g, b, a));
};
float il_color_get_r(il_color v) { return v->r; };
float il_color_get_g(il_color v) { return v->g; };
float il_color_get_b(il_color v) { return v->b; };
float il_color_get_a(il_color v) { return v->a; };
void il_color_set_r(il_color v, float r) { v->r = r; };
void il_color_set_g(il_color v, float g) { v->g = g; };
void il_color_set_b(il_color v, float b) { v->b = b; };
void il_color_set_a(il_color v, float a) { v->a = a; };
void il_color_drop(il_color v) { delete v; };
il_rectangle il_rectangle_construct(int32_t x, int32_t y, int32_t width,
                                    int32_t height) {
  return new Rectangle(x, y, width, height);
}
float il_rectangle_get_x(il_rectangle v) { return v->x; };
float il_rectangle_get_y(il_rectangle v) { return v->y; };
float il_rectangle_get_width(il_rectangle v) { return v->width; };
float il_rectangle_get_height(il_rectangle v) { return v->height; };
void il_rectangle_set_x(il_rectangle v, float x) { v->x = x; };
void il_rectangle_set_y(il_rectangle v, float y) { v->y = y; };
void il_rectangle_set_width(il_rectangle v, float w) { v->width = w; };
void il_rectangle_set_height(il_rectangle v, float h) { v->height = h; };
void il_rectangle_drop(il_rectangle v) { delete v; };
il_image il_image_from_file(const char *file) {
  return new Image(Image::from_file(file));
};
il_image il_image_from_mem(const uint8_t *data, size_t len, ImageFormat fmt) {
  return new Image(
      Image::from_mem(std::vector<uint8_t>(data, data + len), fmt));
};
il_image il_image_from_raw(uint32_t width, uint32_t height, const uint8_t *data,
                           size_t len) {
  return new Image(
      Image::from_raw(width, height, std::vector<uint8_t>(data, data + len)));
};
il_image il_image_blank(uint32_t width, uint32_t height) {
  return new Image(Image::blank(width, height));
};
uint32_t il_image_get_width(il_image ptr) { return ptr->width(); };
uint32_t il_image_get_height(il_image ptr) { return ptr->height(); };
uint8_t il_image_get_channels(il_image ptr) { return ptr->channels(); };
size_t il_image_get_channel_stride(il_image ptr) {
  return ptr->channel_stride();
};
size_t il_image_get_width_stride(il_image ptr) { return ptr->width_stride(); };
size_t il_image_get_height_stride(il_image ptr) {
  return ptr->height_stride();
};
void il_image_drop(il_image v) { delete v; };
uint32_t il_texture_get_width(il_texture ptr) { return ptr->width(); };
uint32_t il_texture_get_height(il_texture ptr) { return ptr->height(); };
void il_texture_set_filter(il_texture ptr, TextureFilter filter) {
  ptr->set_filter(filter);
};
void il_texture_set_wrap(il_texture ptr, TextureWrap wrap) {
  ptr->set_wrap(wrap);
};
il_rectangle il_texture_bounding_box(il_texture ptr) {
  Rectangle *r = new Rectangle(0, 0, 0, 0);
  Rectangle bb = ptr->bounding_box();
  r->x = bb.x;
  r->y = bb.y;
  r->width = bb.width;
  r->height = bb.height;
  return r;
};
void il_texture_copy_texture(il_texture ptr, il_vec2 src, il_vec2 dest,
                             il_texture tx) {
  ptr->copy_texture(tx, *src, *dest);
};
il_image il_texture_to_image(il_texture ptr) {
  return new Image(ptr->to_image());
};
void il_texture_drop(il_texture v) { delete v; };
il_font il_font_from_file(const char *file) { return Font::from_file(file); };
void il_font_drop(il_font v) { delete v; };

void il_shader_drop(il_shader v) {}

}
