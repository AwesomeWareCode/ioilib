#include "hairetsu.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cmath>
#include <cstdint>
#include <format>
#include <string>
#include <unordered_map>
#include <vector>

char asciiC[5] = {' ', '.', 'o', 'O', '#'};

Shader *default_shader_font(Renderer *r);

int roundUp(int numToRound, int multiple) {
  return ((numToRound + multiple - 1) / multiple) * multiple;
}

long roundDown(long n, long m) { return (n / m) * m; }

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  auto fontName = ha_font_get_name(font->mFont);
  Vec2 pos = Vec2(posX, posY);
  for (char ch : text) {
    bool shouldDraw = true;
    auto fontKey = std::format("{}{}{}", fontName, fontSize, ch);
    if (!font->mTextureMap.contains(fontKey)) {
      // get the font's glyph
      auto glyph_id = ha_font_find_glyph(font->mFont, ch);
      ha_glyph_t *glyph =
          ha_face_get_glyph(font->mFace, glyph_id, HA_GLYPH_TYPE_ANY);

      uint8_t *data;
      uint32_t length;
      uint32_t width;
      uint32_t height;

      ha_glyph_rasterize(glyph, &data, &length, &width, &height);

      if (width == 0 || height == 0) {
        continue;
      }

      // convert it to rgba

      // round the width/height
      auto proper_width = roundDown(width, 16);
      if (proper_width < width) {
        proper_width = width;
      }
      int proper_height = roundUp(height + 1, 16);
      double div = (fontSize / 8.0);
      size_t y;
      std::vector<uint8_t> data_converted;

      for (y = 0; y < height; y++) {
        for (int _n = 0; _n < div; _n++) {
          size_t x;
          for (x = 0; x < width; x++) {
            size_t i = (width * y) + x;
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i] > 0 ? 255 : 0);
          }
          while ((x & 15) != 0) {
            data_converted.push_back(0);
            data_converted.push_back(0);
            data_converted.push_back(0);
            data_converted.push_back(255);
            x++;
          }
        }
      }

      while (y <= proper_width * proper_height * 4) {
        data_converted.push_back(0);
        data_converted.push_back(0);
        data_converted.push_back(0);
        data_converted.push_back(0);
        y++;
      }

      if (width != 0 && height != 0) {
        auto texture = load_texture_blank(proper_width, proper_height);
        update_texture(texture, data_converted);
        texture->set_shader(default_shader());

        font->mTextureMap.insert_or_assign(fontKey, texture);
      } else {
        shouldDraw = false;
        pos.x += fontSize;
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
