#include "hairetsu.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <format>
#include <string>
#include <unordered_map>
#include <vector>

Shader *default_shader_font(Renderer *r);

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  auto fontName = ha_font_get_name(font->mFont);
  Vec2 pos = Vec2(posX, posY);
  for (char ch : text) {
    if (ch == ' ') {
      pos.x += fontSize;
      continue;
    }
    bool shouldDraw = true;
    auto fontKey = std::format("{}{}{}", fontName, fontSize, ch);
    if (!font->mTextureMap.contains(fontKey)) {

      // get the font's glyph
      auto glyph_id = ha_font_find_glyph(font->mFont, ch);
      ha_glyph_t *glyph =
          ha_face_get_glyph(font->mFace, glyph_id, HA_GLYPH_TYPE_ANY);

      char *data;
      uint32_t length;
      uint32_t width;
      uint32_t height;

      ha_glyph_rasterize(glyph, &data, &length, &width, &height);

      // length *= 16;
      // generate the texture
      if (width != 0 && height != 0) {
        auto texture = load_texture_blank_ex(width, height, length,
                                             TextureFormat::R8_UNORM);
        update_texture(texture, std::vector<uint8_t>(data, data + length));
        texture->set_shader(default_shader_font(this));

        font->mTextureMap.insert_or_assign(fontKey, texture);
      } else {
        shouldDraw = false;
      }
    }

    if (shouldDraw) {
      auto tex = font->mTextureMap.at(fontKey);
      this->draw_texture(tex, Rectangle(0, 0, tex->width(), tex->height()),
                         Rectangle(pos.x, pos.y, tex->width(), tex->height()),
                         Vec2(0, 0), 0, color);
      pos.x += tex->width();
    }
  }
}
