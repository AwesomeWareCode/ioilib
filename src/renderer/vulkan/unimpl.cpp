#include "ioilib/utils/print.hpp"
#include "vulkan.hpp"
#include <stdexcept>

void VulkanRenderer::begin_rendering() { println("begin_rendering"); };
void VulkanRenderer::end_rendering() { println("end_rendering"); };
void VulkanRenderer::begin_texture_render(RenderTexture &target) {
  println("begin_texture_render");
};
void VulkanRenderer::end_texture_render() { println("end_texture_render"); };
void VulkanRenderer::begin_shader_mode(Shader *shader) {
  println("begin_shader_mode");
};
void VulkanRenderer::end_shader_mode() { println("end_shader_mode"); };
void VulkanRenderer::clear_background(Color color) {
  println("clear_background");
};
int64_t VulkanRenderer::fps() {
  println("fps");
  return 0;
};
void VulkanRenderer::set_target_fps(int64_t fps) { println("set_target_fps"); };
Texture &VulkanRenderer::load_texture(std::string fileName) {
  throw std::runtime_error("load_texture\n");
};
Texture &VulkanRenderer::load_texture_from_image(Image image) {
  throw std::runtime_error("load_texture_from_image\n");
};
RenderTexture &VulkanRenderer::create_render_texture(int width, int height) {
  throw std::runtime_error("create_render_texture\n");
};
void VulkanRenderer::update_texture(Texture *texture, std::vector<uint8_t>) {
  println("update_texture");
};
void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  println("draw_texture");
};
void VulkanRenderer::draw_text(std::string text, int posX, int posY,
                               int fontSize, Color color) {
  println("draw_text");
};
int VulkanRenderer::measure_text(std::string text, int fontSize) {
  println("measure_text");
  return 0;
};
Shader *VulkanRenderer::load_shader(std::vector<uint32_t> vertBuffer,
                                    std::vector<uint32_t> fragBuffer) {
  println("load_shader");
  return NULL;
};