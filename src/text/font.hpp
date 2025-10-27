#include "ankerl/unordered_dense.h"
#include "ioilib/types.hpp"
#include <hairetsu.h>
#include <list>

typedef struct {
  Rectangle rect;
  double baseline;
} IDK;
typedef struct {
  ha_fontfile_t *file;
  size_t counter;
} FontMultiReference;

class Font::FontInternal {
public:
  struct ha_font *font = nullptr;
  struct ha_face *face = nullptr;
  FontMultiReference *ref;

  Texture *texture = nullptr;
  Vec2 cursor = Vec2(0, 0);
  double curHighestHeight = 0;

  ankerl::unordered_dense::map<std::string, std::optional<IDK>> coordMap;
  std::list<Texture *> scratchTextures;

  ~FontInternal() {
    ha_release(face);
    ha_release(font);
    for (auto tex : scratchTextures) {
      delete tex;
    }
    delete texture;
  }
};
