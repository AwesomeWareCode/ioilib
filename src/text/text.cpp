
#include "hairetsu.h"
#include "ioilib/types.hpp"
#include <cstdint>
#include <ioilib/renderer.hpp>
#include <string>
#include <vector>

Glyph::~Glyph() { ha_glyph_free(this->mGlyph); };

GlyphMetrics Glyph::get_metrics() {
  return ha_glyph_get_metrics(this->mGlyph);
};

uint32_t Glyph::get_id() { return ha_glyph_get_id(this->mGlyph); };

GlyphType Glyph::get_type() { return ha_glyph_get_type(this->mGlyph); };

bool Glyph::get_has_data() { return ha_glyph_get_has_data(this->mGlyph); };

std::optional<std::wstring> Glyph::get_svg() {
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

uint32_t Face::get_upem() { return ha_face_get_upem(this->mFace); };
uint32_t Face::get_scale() { return ha_face_get_scale(this->mFace); };
uint32_t Face::get_ppem() { return ha_face_get_ppem(this->mFace); };
uint32_t Face::get_glyph_count() {
  return ha_face_get_glyph_count(this->mFace);
};
Face Face::get_fallback() {
  Face face;
  face.mFace = ha_face_get_fallback(this->mFace);
  return face;
};
void Face::set_fallback(Face face) {
  return ha_face_set_fallback(this->mFace, face.mFace);
};
bool Face::get_hinting() { return ha_face_get_hinting(this->mFace); };
void Face::set_hinting(bool value) {
  return ha_face_set_hinting(this->mFace, value);
};
float Face::get_dpi() { return ha_face_get_dpi(this->mFace); };
void Face::set_dpi(float value) { return ha_face_set_dpi(this->mFace, value); };
float Face::get_pt() { return ha_face_get_pt(this->mFace); };
void Face::set_pt(float value) { return ha_face_set_pt(this->mFace, value); };
float Face::get_px() { return ha_face_get_px(this->mFace); };
void Face::set_px(float value) { return ha_face_set_px(this->mFace, value); };
FontMetrics Face::get_global_metrics() {
  return ha_face_get_global_metrics(this->mFace);
};
Glyph Face::get_glyph(uint32_t glyphId, GlyphType type) {
  Glyph glyph;
  glyph.mGlyph = ha_face_get_glyph(this->mFace, glyphId, type);
  return glyph;
};

std::string Font::get_name() { return ha_font_get_name(this->mFont); };
std::string Font::get_family() { return ha_font_get_family(this->mFont); };
std::string Font::get_subfamily() {
  return ha_font_get_subfamily(this->mFont);
};
std::string Font::get_type() { return ha_font_get_type(this->mFont); };
uint32_t Font::get_glyph_count() {
  return ha_font_get_glyph_count(this->mFont);
};
uint32_t Font::get_upem() { return ha_font_get_upem(this->mFont); };
uint32_t Font::get_lowest_ppem() {
  return ha_font_get_lowest_ppem(this->mFont);
};
FontMetrics Font::get_global_metrics() {
  return ha_font_get_global_metrics(this->mFont);
};
uint32_t Font::find_glyph(uint32_t codepoint) {
  return ha_font_find_glyph(this->mFont, codepoint);
};
GlyphMetrics Font::glyph_metrics_for(uint32_t glyphID) {
  return ha_font_glyph_metrics_for(this->mFont, glyphID);
};
Face Font::create_face() {
  Face face;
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
std::string FontFile::get_type() {
  return ha_fontfile_get_type(this->mFontFile);
};
std::string FontFile::get_name() {
  return ha_fontfile_get_name(this->mFontFile);
};

std::vector<Font> FontFile::get_fonts() {
  struct ha_font_t *target;
  size_t num = ha_fontfile_get_fonts(this->mFontFile, &target);
  std::vector<Font> fonts;
  for (int i = 0; i < num; i++) {
    Font f;
    f.mFont = target;
    fonts.push_back(f);
  }
  return fonts;
};
