#include "font.hpp"
#include "fontdue.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

void Renderer::draw_text(Font *font, std::string text, int posX, int posY,
                         int fontSize, Color color) {
  if (!font) {
    return;
  }
  Vec2 pos = Vec2(posX, posY);
  char fontKey[255];
  int i = 0;
  for (char ch : text) {
    memset(fontKey, 0, 255);
    snprintf(fontKey, 255, "%d%c%0.2f%0.2f%0.2f", fontSize, ch, color.r,
             color.g, color.b);
    if (!font->mInternel->coordMap.contains(fontKey)) {
      metrics metrics;
      uint8_t *data;
      size_t data_size;
      fd_rasterize(font->mInternel->font, ch, fontSize, &metrics, &data,
                   &data_size);

      size_t width = metrics.width;
      size_t height = metrics.height;

      if (width == 0 || height == 0) {
        std::optional<IDK> none = {};
        font->mInternel->coordMap.insert_or_assign(fontKey, none);
        continue;
      }

      // convert it to rgba
      std::vector<uint8_t> data_converted;

      int n = 0;
      for (n = 0; n < data_size; n++) {
        data_converted.push_back(color.b);
        data_converted.push_back(color.g);
        data_converted.push_back(color.r);
        data_converted.push_back(data[n]);
      }

      ioilib_rust_type_free(data);

      auto texture = load_texture_blank_ex(width, height, width * height * 4,
                                           TextureFormat::R8G8B8A8_UNORM);
      if (font->mInternel->mShader)
        texture->set_shader(font->mInternel->mShader);
      update_texture(texture, data_converted);

      if (height > font->mInternel->curHighestHeight) {
        font->mInternel->curHighestHeight = height;
      }

      IDK idk = {
          .baseline = ((int32_t)metrics.height - fontSize) + metrics.ymin,
          .texture = texture,
      };

      font->mInternel->coordMap.insert_or_assign(fontKey, idk);

      font->mInternel->cursor.x += width;
      if (font->mInternel->cursor.x >= 4096) {
        font->mInternel->cursor.x = 0;
        font->mInternel->cursor.y = font->mInternel->curHighestHeight;
        font->mInternel->curHighestHeight = 0;
      }
    }

    // don't do an else statement here because if it was false here itmight've
    // become true above
    if (font->mInternel->coordMap.contains(fontKey)) {
      auto c = font->mInternel->coordMap.at(fontKey);
      if (c.has_value()) {
        auto idk = c.value();

        auto baseline = idk.baseline;

        this->draw_texture(idk.texture, idk.texture->bounding_box(),
                           Rectangle(pos.x, pos.y - baseline,
                                     idk.texture->width(),
                                     idk.texture->height()),
                           color);
        pos.x += idk.texture->width() + 3;
      } else {
        pos.x += fontSize / 2.0;
      }
    }
  }
}
