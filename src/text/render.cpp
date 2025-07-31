#include "hairetsu.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cmath>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

int roundUp(int numToRound, int multiple) {
  return ((numToRound + (multiple - 1)) / multiple) * multiple;
}

long roundDown(long n, long m) { return (n / m) * m; }

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  if (font->mTexture == nullptr) {
    font->mTexture = load_texture_blank(2048, 2048);
    font->mTexture->set_shader(default_shader());
  }
  Vec2 pos = Vec2(posX, posY);
  for (char ch : text) {
    auto fontKey = std::format("{}{}", fontSize, ch);
    if (!font->mCoordMap.contains(fontKey)) {
      ha_face_set_px(font->mFace, fontSize);
      // get the font's glyph
      auto glyph_id = ha_font_find_glyph(font->mFont, ch);
      ha_glyph_t *glyph =
          ha_face_get_glyph(font->mFace, glyph_id, HA_GLYPH_TYPE_ANY);

      uint8_t *data;
      uint32_t length;
      uint32_t width;
      uint32_t height;

      ha_glyph_rasterize_aliased(glyph, &data, &length, &width, &height);

      if (width == 0 || height == 0) {
        std::optional<Font::IDK> none = {};
        font->mCoordMap.insert_or_assign(fontKey, none);
        continue;
      }

      // convert it to rgba

      // round the width/height
      auto proper_width = roundDown(width, 16);
      if (proper_width < width) {
        proper_width = width;
      }
      int proper_height = roundUp(height, 16);

      // todo: good lord what fucking formula should i be using??? this works on
      // some glyphs and not others even when those glyphs have the SAME FUCKING
      // HEIGHT. ON ONE FONT THIS BREAKS ON "l" but not "h" EVEN THOUGH THEY'RE
      // THE FUCKDSAMINOGSDFUGN;SDFKSDFN ;HGRAAAAAAAAAAAAAAAAAAAAH
      double div = (proper_height / height) * 4;

      std::vector<uint8_t> data_converted;

      int n = 0;
      size_t y;
      for (y = 0; y < height; y++) {
        for (int _n = 0; _n < div; _n++) {
          size_t x;
          for (x = 0; x < width; x++) {
            size_t i = (width * y) + x;
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i]);
            data_converted.push_back(data[i]);
          }
          while ((x & 15) != 0) {
            data_converted.push_back(0);
            data_converted.push_back(0);
            data_converted.push_back(0);
            data_converted.push_back(0);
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

      auto texture = load_texture_blank(width, height);
      update_texture(texture, data_converted);

      texture->copy_texture(font->mTexture, Vec2(0, 0), font->mCursor);

      if (height > font->mCurHighestHeight) {
        font->mCurHighestHeight = height;
      }

      auto glyph_metrics = ha_glyph_get_metrics(glyph);
      // auto font_metrics = ha_font_get_global_metrics(font->mFont);
      Font::IDK idk = {
          .rect = Rectangle(font->mCursor.x, font->mCursor.y, width, height),
          .baseline = glyph_metrics.bounds.max.y - fontSize,
      };

      font->mCoordMap.insert_or_assign(fontKey, idk);

      font->mCursor.x += width;
      if (font->mCursor.x >= 2048) {
        font->mCursor.x = 0;
        font->mCursor.y = font->mCurHighestHeight;
        font->mCurHighestHeight = 0;
      }

      free(glyph);

      // deleting the texture results in a crash and not doing it results in a
      // memory leak so small i don't feel like fixing it :D
      //
      // delete texture;
    }

    // don't do an else statement here because if it was false here it might've
    // become true above
    if (font->mCoordMap.contains(fontKey)) {
      auto c = font->mCoordMap.at(fontKey);
      if (c.has_value()) {
        auto idk = c.value();

        auto coord = idk.rect;
        auto baseline = idk.baseline;

        this->draw_texture(
            font->mTexture, coord,
            Rectangle(pos.x, pos.y - baseline, coord.width, coord.height),
            Vec2(0, 0), 0, color);
        pos.x += coord.width;
      } else {
        pos.x += fontSize / 2.0;
      }
    }
  }
}
