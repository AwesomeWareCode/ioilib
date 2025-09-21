#include "font.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdlib>
#include <hairetsu.h>
#include <ioilib/types.hpp>
#include <mutex>
#include <vector>

std::mutex initLock;
bool isInitialized = false;

std::vector<Font *> Font::from_file(const char *path) {
  initLock.lock();
  if (!isInitialized) {
    ha_try_initialize();
    isInitialized = true;
  }
  initLock.unlock();

  FontMultiReference *ref =
      (FontMultiReference *)malloc(sizeof(FontMultiReference));
  ref->file = ha_fontfile_from_file(path);
  ref->counter = 0;
  std::vector<Font *> fonts;
  ha_font_t **data = ha_fontfile_get_fonts(ref->file);
  for (int i = 0; i < ha_fontfile_get_font_count(ref->file); i++) {
    Font *font = new Font();
    font->mInternel = new Font::FontInternal();
    font->mInternel->font = data[i];
    font->mInternel->face = ha_font_create_face(font->mInternel->font);
    font->mInternel->ref = ref;
    fonts.push_back(font);
    ++ref->counter;
  }
  return fonts;
}

Font::~Font() {
  if (mInternel->ref != nullptr) {
    mInternel->ref->counter--;
    if (mInternel->ref->counter <= 0) {
      ha_release(mInternel->ref->file);
      free(mInternel->ref);
    }
  }

  delete mInternel;
}
