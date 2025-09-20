#include "hairetsu.h"
#include <cstdlib>
#include <cstring>
#include <hairetsu.h>
#include <ioilib/types.hpp>
#include <mutex>
#include <vector>

std::mutex initLock;
int64_t initialized = 0;

std::vector<Font *> Font::from_file(const char *path) {
  initLock.lock();
  if (initialized <= 0) {
    ha_try_initialize();
  }
  initialized++;
  initLock.unlock();

  // char *p = (char *)malloc(256);
  // memset(p, 0, 256);
  // strncpy(p, path, 255);
  ha_fontfile_t *file = ha_fontfile_from_file(path);
  std::vector<Font *> fonts;
  ha_font_t **data = ha_fontfile_get_fonts(file);
  for (int i = 0; i < ha_fontfile_get_font_count(file); i++) {
    Font *font = new Font();
    font->mFont = data[i];
    font->mFace = ha_font_create_face(font->mFont);
    fonts.push_back(font);
  }
  return fonts;
}

Font::~Font() {
  initLock.lock();
  initialized--;
  if (initialized <= 0) {
    // ha_try_shutdown();
  }
  initLock.unlock();
}
