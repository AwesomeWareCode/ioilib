#include "hairetsu.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <cstdlib>
#include <format>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

static char vertShader[] = "#version 450\n"
                           "layout(location = 0) in vec2 inPosition;\n"
                           "layout(location = 1) in vec3 inColor;\n"
                           "layout(location = 2) in vec2 inTexCoord;\n"
                           "layout(location = 0) out vec3 fragColor;\n"
                           "layout(location = 1) out vec2 fragTexCoord;\n"
                           "void main() {\n"
                           "  gl_Position = vec4(inPosition, 0.0, 1.0);\n"
                           "  fragColor = inColor;\n"
                           "  fragTexCoord = inTexCoord;\n"
                           "}";

static char fragShader[] = "#version 450\n"
                           "layout(location = 0) out vec4 outColor;\n"
                           "layout(location = 0) in vec3 fragColor;\n"
                           "layout(location = 1) in vec2 fragTexCoord;\n"
                           "layout(binding = 0) uniform sampler2D texSampler;\n"
                           "void main() {\n"
                           "  vec2 texCoord = fragTexCoord;\n"
                           "  outColor = texture(texSampler, texCoord);\n"
                           "}\n";

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  if (font->mTexture == nullptr) {
    font->mTexture = load_texture_blank(4096, 4096);
    font->mTexture->set_shader(this->load_shader(vertShader, fragShader));
  }
  Vec2 pos = Vec2(posX, posY);
  for (char ch : text) {
    auto fontKey =
        std::format("{}{}{}{}{}", fontSize, ch, color.r, color.g, color.b);
    if (!font->mCoordMap.contains(fontKey)) {
      ha_face_set_px(font->mFace, fontSize);

      auto glyph_id = ha_font_find_glyph(font->mFont, ch);
      ha_glyph_t *glyph =
          ha_face_get_glyph(font->mFace, glyph_id, HA_GLYPH_TYPE_ANY);
      if (glyph == NULL) {
          continue;
      }

      uint32_t length;
      uint32_t width;
      uint32_t height;
      uint8_t *data;
      ha_glyph_rasterize(glyph, &data, &length, &width, &height);

      if (width == 0 || height == 0) {
        std::optional<Font::IDK> none = {};
        font->mCoordMap.insert_or_assign(fontKey, none);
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

      auto texture = load_texture_blank_ex(width, height, width * height * 4,
                                           TextureFormat::R8G8B8A8_UNORM);
      update_texture(texture, data_converted);

      texture->copy_texture(font->mTexture, Vec2(0, 0), font->mCursor);

      if (height > font->mCurHighestHeight) {
        font->mCurHighestHeight = height;
      }

      auto glyph_metrics = ha_glyph_get_metrics(glyph);
      Font::IDK idk = {
          .rect = Rectangle(font->mCursor.x, font->mCursor.y, width, height),
          .baseline = glyph_metrics.bounds.max.y - fontSize,
      };

      font->mCoordMap.insert_or_assign(fontKey, idk);

      font->mCursor.x += width;
      if (font->mCursor.x >= 4096) {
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
            Color::white());
        pos.x += coord.width;
      } else {
        pos.x += fontSize / 2.0;
      }
    }
  }
}