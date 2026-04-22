#include "font.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ioilib/types.hpp>
#include <vector>

Font *Font::from_file(std::string path) {
  std::vector<Font *> fonts;
  Font *font = new Font();
  font->mInternel = new Font::FontInternal();

  std::ifstream f(path);

  size_t s = std::filesystem::file_size(path);

  std::vector<uint8_t> buf;
  buf.resize(s);
  f.read((char *)buf.data(), s);
  f.close();

  const char *err = fd_from_bytes(buf.data(), s, font_settings_default(),
                                  &font->mInternel->font);
  if (err != nullptr) {
    panic("ERROR LOADING {}: {}", path.c_str(), err);
  }

  return font;
}

Font::~Font() {
  ioilib_rust_type_free(mInternel->font);
  delete mInternel;
}

void Font::set_shader(Shader *shader) { mInternel->mShader = shader; }
