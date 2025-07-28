
#include "hairetsu.h"
#include "ioilib/types.hpp"
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <ioilib/renderer.hpp>
#include <string>
#include <vector>

GlyphMetrics Glyph::metrics() { return ha_glyph_get_metrics(this->mGlyph); };

uint32_t Glyph::id() { return ha_glyph_get_id(this->mGlyph); };

GlyphType Glyph::type() { return ha_glyph_get_type(this->mGlyph); };

bool Glyph::has_data() { return ha_glyph_get_has_data(this->mGlyph); };

std::optional<std::wstring> Glyph::svg() {
  uint32_t length = 0;
  auto data = ha_glyph_get_svg(this->mGlyph, &length);
  if (data == NULL) {
    return {};
  } else {
    return std::wstring(data, data + length);
  }
};

Bitmap Glyph::rasterize() {
  Bitmap bitmap;
  uint8_t *data;
  uint32_t length;
  ha_glyph_rasterize(this->mGlyph, &data, &length, &bitmap.width,
                     &bitmap.height);
  bitmap.data = std::vector<uint8_t>(data, data + length);
  return bitmap;
};

Bitmap Glyph::rasterize_aliased() {
  Bitmap bitmap;
  uint8_t *data;
  uint32_t length;
  ha_glyph_rasterize_aliased(this->mGlyph, &data, &length, &bitmap.width,
                             &bitmap.height);
  bitmap.data = std::vector<uint8_t>(data, data + length);
  return bitmap;
};

uint32_t FontFace::upem() { return ha_face_get_upem(this->mFace); };
uint32_t FontFace::scale() { return ha_face_get_scale(this->mFace); };
uint32_t FontFace::ppem() { return ha_face_get_ppem(this->mFace); };
uint32_t FontFace::glyph_count() {
  return ha_face_get_glyph_count(this->mFace);
};
FontFace FontFace::fallback() {
  FontFace face;
  face.mFace = ha_face_get_fallback(this->mFace);
  return face;
};
void FontFace::set_fallback(FontFace face) {
  return ha_face_set_fallback(this->mFace, face.mFace);
};
bool FontFace::hinting() { return ha_face_get_hinting(this->mFace); };
void FontFace::set_hinting(bool value) {
  return ha_face_set_hinting(this->mFace, value);
};
float FontFace::dpi() { return ha_face_get_dpi(this->mFace); };
void FontFace::set_dpi(float value) {
  return ha_face_set_dpi(this->mFace, value);
};
float FontFace::pt() { return ha_face_get_pt(this->mFace); };
void FontFace::set_pt(float value) {
  return ha_face_set_pt(this->mFace, value);
};
float FontFace::px() { return ha_face_get_px(this->mFace); };
void FontFace::set_px(float value) {
  return ha_face_set_px(this->mFace, value);
};
FontMetrics FontFace::global_metrics() {
  return ha_face_get_global_metrics(this->mFace);
};
Glyph FontFace::glyph(uint32_t glyphId, GlyphType type) {
  Glyph glyph;
  glyph.mGlyph = ha_face_get_glyph(this->mFace, glyphId, type);
  return glyph;
};

std::string Font::name() { return ha_font_get_name(this->mFont); };
std::string Font::family() { return ha_font_get_family(this->mFont); };
std::string Font::subfamily() { return ha_font_get_subfamily(this->mFont); };
std::string Font::type() { return ha_font_get_type(this->mFont); };
uint32_t Font::glyph_count() { return ha_font_get_glyph_count(this->mFont); };
uint32_t Font::upem() { return ha_font_get_upem(this->mFont); };
uint32_t Font::lowest_ppem() { return ha_font_get_lowest_ppem(this->mFont); };
FontMetrics Font::global_metrics() {
  return ha_font_get_global_metrics(this->mFont);
};
uint32_t Font::find_glyph(uint32_t codepoint) {
  return ha_font_find_glyph(this->mFont, codepoint);
};
GlyphMetrics Font::glyph_metrics_for(uint32_t glyphID) {
  return ha_font_glyph_metrics_for(this->mFont, glyphID);
};
FontFace Font::create_face() {
  FontFace face;
  face.mFace = ha_font_create_face(this->mFont);
  return face;
};
FontFile FontFile::from_memory(std::vector<uint8_t> data) {
  FontFile file;
  file.mFontFile = ha_fontfile_from_memory(data.data(), data.size());
  return file;
};
FontFile FontFile::from_memory_with_name(std::vector<uint8_t> data,
                                         std::string name) {
  FontFile file;

  file.mFontFile =
      ha_fontfile_from_memory_with_name(data.data(), data.size(), name.c_str());

  return file;
};
FontFile FontFile::from_file(std::string name) {
  FontFile file;

  file.mFontFile = ha_fontfile_from_file(name.c_str());

  return file;
};
std::string FontFile::type() { return ha_fontfile_get_type(this->mFontFile); };
std::string FontFile::name() { return ha_fontfile_get_name(this->mFontFile); };

std::vector<Font *> FontFile::fonts() {
  struct ha_font_t **target;
  size_t num = ha_fontfile_get_fonts(this->mFontFile, target);
  std::vector<Font *> fonts;
  for (int i = 0; i < num; i++) {
    Font *f = (Font *)malloc(sizeof(Font));
    f->mFont = target[i];
    fonts.push_back(f);
  }
  return fonts;
};

std::string FontInfo::path() { return ha_info_get_path(mInfo); };
std::string FontInfo::name() { return ha_info_get_name(mInfo); };
std::string FontInfo::postscript_name() {
  return ha_info_get_postscript_name(mInfo);
};
std::string FontInfo::family_name() { return ha_info_get_family_name(mInfo); };
std::string FontInfo::subfamily_name() {
  return ha_info_get_subfamily_name(mInfo);
};
std::string FontInfo::sample_text() { return ha_info_get_sample_text(mInfo); };
GlyphType FontInfo::outline_type() { return ha_info_get_outline_type(mInfo); };
bool FontInfo::is_variable() { return ha_info_get_is_variable(mInfo); };
bool FontInfo::is_realizable() { return ha_info_get_is_realizable(mInfo); };
bool FontInfo::has_character(char character) {
  return ha_info_get_has_character(mInfo, character);
};
Font FontInfo::realize() {
  Font f;
  f.mFont = ha_info_realize(mInfo);
  return f;
};

std::string FontFamily::name() { return ha_family_get_name(mFamily); };
uint32_t FontFamily::face_info_count() {
  return ha_family_get_face_info_count(mFamily);
};
std::vector<FontInfo *> FontFamily::face_infos() {
  struct ha_info_t **target = ha_family_get_face_infos(this->mFamily);
  auto num = ha_family_get_face_info_count(this->mFamily);
  std::vector<FontInfo *> fonts;
  for (int i = 0; i < num; i++) {
    FontInfo *f = (FontInfo *)malloc(sizeof(FontInfo));
    f->mInfo = target[i];
    fonts.push_back(f);
  }
  return fonts;
};
bool FontFamily::has_character(uint32_t character) {
  return ha_family_has_character(mFamily, character);
};
FontInfo FontFamily::first_with(uint32_t character) {
  FontInfo info;
  info.mInfo = ha_family_get_first_with(mFamily, character);
  return info;
};
void FontFamily::add_face_info(FontInfo info) {
  ha_family_add_face_info(mFamily, info.mInfo);
};

FontCollection FontCollection::create_from_system(bool update) {
  FontCollection col;
  col.mCollection = ha_collection_create_from_system(update);
  return col;
};
FontCollection FontCollection::create() {
  FontCollection col;
  col.mCollection = ha_collection_create();
  assert(col.mCollection);
  return col;
};
uint32_t FontCollection::family_count() {
  return ha_collection_get_family_count(mCollection);
};
std::vector<FontFamily *> FontCollection::families() {
  auto data = ha_collection_get_families(mCollection);
  std::vector<FontFamily *> families;
  for (int i = 0; i < family_count(); i++) {
    FontFamily *family = (FontFamily *)malloc(sizeof(FontFamily));
    family->mFamily = data[i];
    families.push_back(family);
  }
  return families;
};
void FontCollection::add_family(FontFamily fam) {
  ha_collection_add_family(mCollection, fam.mFamily);
};

FontCollection::~FontCollection() {}

FontFamily::~FontFamily() { ha_release(mFamily); }

FontFile::~FontFile() { ha_release(mFontFile); }

Font::~Font() { ha_release(mFont); }

FontFace::~FontFace() { ha_release(mFace); }

Glyph::~Glyph() { ha_glyph_free(this->mGlyph); };

FontInfo::~FontInfo() { ha_release(mInfo); }