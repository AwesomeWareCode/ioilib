#include "../utils/ioilib_rust.h"
#include "ankerl/unordered_dense.h"
#include "fontdue.h"
#include "ioilib/types.hpp"
#include <list>

typedef struct {
  Rectangle rect;
  int32_t baseline;
} IDK;

class Font::FontInternal {
public:
  fontdue_font font;

  Texture *texture = nullptr;
  Vec2 cursor = Vec2(0, 0);
  double curHighestHeight = 0;

  ankerl::unordered_dense::map<std::string, std::optional<IDK>> coordMap;
  std::list<Texture *> scratchTextures;

  ~FontInternal() {
    for (auto tex : scratchTextures) {
      delete tex;
    }
    delete texture;
  }
};
