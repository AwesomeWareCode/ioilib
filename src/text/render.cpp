#include "font.hpp"
#include "hairetsu.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <cstdlib>
#include <format>
#include <string>
#include <vector>

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  if (font->mInternel->texture == nullptr) {
    font->mInternel->texture = load_texture_blank(4096, 4096);
    font->mInternel->texture->set_shader(this->default_shader());
  }
  Vec2 pos = Vec2(posX, posY);
  for (char ch : text) {
    auto fontKey =
        std::format("{}{}{}{}{}", fontSize, ch, color.r, color.g, color.b);
    if (!font->mInternel->coordMap.contains(fontKey)) {
      ha_face_set_px(font->mInternel->face, fontSize);

      auto glyph_id = ha_font_find_glyph(font->mInternel->font, ch);
      ha_glyph_t *glyph =
          ha_face_get_glyph(font->mInternel->face, glyph_id, HA_GLYPH_TYPE_ANY);
      if (glyph == NULL) {
        continue;
      }

      uint32_t length;
      uint32_t width;
      uint32_t height;
      uint8_t *data;
      ha_glyph_rasterize(glyph, &data, &length, &width, &height);

      if (width == 0 || height == 0) {
        std::optional<IDK> none = {};
        font->mInternel->coordMap.insert_or_assign(fontKey, none);
        ha_glyph_free(glyph);
        continue;
      }

      // convert it to rgba
      std::vector<uint8_t> data_converted;

      int n = 0;
      for (n = 0; n < length; n++) {
        data_converted.push_back(color.b);
        data_converted.push_back(color.g);
        data_converted.push_back(color.r);
        data_converted.push_back(data[n]);
      }
      ha_release(data);

      auto texture = load_texture_blank_ex(width, height, width * height * 4,
                                           TextureFormat::R8G8B8A8_UNORM);
      update_texture(texture, data_converted);

      texture->copy_texture(font->mInternel->texture, Vec2(0, 0),
                            font->mInternel->cursor);

      font->mInternel->scratchTextures.push_back(texture);

      if (height > font->mInternel->curHighestHeight) {
        font->mInternel->curHighestHeight = height;
      }

      ha_glyph_metrics_t glyph_metrics = ha_glyph_get_metrics(glyph);
      IDK idk = {
          .rect = Rectangle(font->mInternel->cursor.x,
                            font->mInternel->cursor.y, width, height),
          .baseline = glyph_metrics.bounds.max.y - fontSize,
      };
      ha_glyph_free(glyph);

      font->mInternel->coordMap.insert_or_assign(fontKey, idk);

      font->mInternel->cursor.x += width;
      if (font->mInternel->cursor.x >= 4096) {
        font->mInternel->cursor.x = 0;
        font->mInternel->cursor.y = font->mInternel->curHighestHeight;
        font->mInternel->curHighestHeight = 0;
      }
    }

    // don't do an else statement here because if it was false here it might've
    // become true above
    if (font->mInternel->coordMap.contains(fontKey)) {
      auto c = font->mInternel->coordMap.at(fontKey);
      if (c.has_value()) {
        auto idk = c.value();

        auto coord = idk.rect;
        auto baseline = idk.baseline;

        this->draw_texture(
            font->mInternel->texture, coord,
            Rectangle(pos.x, pos.y - baseline, coord.width, coord.height),
            Color::white());
        pos.x += coord.width;
      } else {
        pos.x += fontSize / 2.0;
      }
    }
  }
}
