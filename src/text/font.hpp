#include "../utils/ioilib_rust.h"
#include "ankerl/unordered_dense.h"
#include "fontdue.h"
#include "ioilib/types.hpp"
#include <list>

typedef struct {
  int32_t baseline;
  Texture *texture;
} IDK;

class Font::FontInternal {
public:
  Shader *mShader;
  fontdue_font font;

  Vec2 cursor = Vec2(0, 0);
  double curHighestHeight = 0;

  ankerl::unordered_dense::map<std::string, std::optional<IDK>> coordMap;

  ~FontInternal() {}
};
