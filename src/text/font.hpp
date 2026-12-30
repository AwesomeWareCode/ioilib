#include "../utils/ioilib_rust.h"
#include <optional>

#ifndef IOILIB_WEB
#include "ankerl/unordered_dense.h"
#else
#include <unordered_map>
#endif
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

  double curHighestHeight = 0;

#ifndef IOILIB_WEB
  ankerl::unordered_dense::map<std::string, std::optional<IDK>> coordMap;
#else
  std::unordered_map<std::string, std::optional<IDK>> coordMap;
#endif

  ~FontInternal() {}
};
