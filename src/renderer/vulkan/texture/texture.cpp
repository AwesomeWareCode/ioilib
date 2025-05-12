#include "texture.hpp"
#include "../vulkan.hpp"

Texture &VulkanRenderer::load_texture(std::string fileName) {
  panic("load_texture\n");
};
Texture &VulkanRenderer::load_texture_from_image(Image image) {
  panic("load_texture_from_image\n");
};
void VulkanRenderer::update_texture(Texture *texture, std::vector<uint8_t>) {
  println("update_texture");
};
void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  println("draw_texture");
};