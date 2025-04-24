#include "../../vulkan.hpp"
#include <stdexcept>

void VulkanRenderer::begin_rendering() { printf("begin_rendering\n"); };
void VulkanRenderer::end_rendering() { printf("end_rendering\n"); };
void VulkanRenderer::begin_texture_render(RenderTexture &target) {
  printf("begin_texture_render\n");
};
void VulkanRenderer::end_texture_render() { printf("end_texture_render\n"); };
void VulkanRenderer::begin_shader_mode(Shader *shader) {
  printf("begin_shader_mode\n");
};
void VulkanRenderer::end_shader_mode() { printf("end_shader_mode\n"); };
void VulkanRenderer::clear_background(Color color) {
  printf("clear_background\n");
};
int64_t VulkanRenderer::fps() {
  printf("fps\n");
  return 0;
};
void VulkanRenderer::set_target_fps(int64_t fps) {
  printf("set_target_fps\n");
};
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
  printf("update_texture\n");
};
void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  printf("draw_texture\n");
};
void VulkanRenderer::draw_text(std::string text, int posX, int posY,
                               int fontSize, Color color) {
  printf("draw_text\n");
};
int VulkanRenderer::measure_text(std::string text, int fontSize) {
  printf("measure_text\n");
  return 0;
};
Shader *VulkanRenderer::load_shader(std::vector<uint32_t> vertBuffer,
                                    std::vector<uint32_t> fragBuffer) {
  printf("load_shader\n");
  return NULL;
};