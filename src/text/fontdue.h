#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct font_settings_t {
  uint32_t collection_index;
  float scale;
  bool load_substitutions;
} font_settings;

// Default font settings
font_settings font_settings_default();

typedef struct line_metrics_t {
  float ascent;
  float descent;
  float line_gap;
  float new_line_size;
} line_metrics;

typedef struct outline_bounds_t {
  float xmin;
  float ymin;
  float width;
  float height;
} outline_bounds;

typedef struct metrics_t {
  int32_t xmin;
  int32_t ymin;
  size_t width;
  size_t height;
  float advance_width;
  float advance_height;
  outline_bounds bounds;
} metrics;

typedef struct glyph_raster_config_t {
  uint16_t glyph_index;
  float px;
  size_t font_hash;
} glyph_raster_config;

// Represents a font. Fonts are immutable after creation and owns its own copy
// of the font data.
typedef struct fontdue_font_t *fontdue_font;

// Constructs a font from an array of bytes.
const char *fd_from_bytes(const uint8_t *data, size_t len,
                          font_settings_t settings, fontdue_font *out);

// Returns a precomputed hash for the font file.
size_t fd_file_hash(fontdue_font f);

// Gets the total glyphs in the font.
uint16_t fd_glyph_count(fontdue_font f);

// Checks if the font has a glyph for the given character.
bool fd_has_glyph(fontdue_font f, wchar_t character);

// Retrieves the horizontal scaled kerning value for two adjacent characters.
//
// Arguments
//
// left - The character on the left hand side of the pairing.
//
// right - The character on the right hand side of the pairing.
//
// px - The size to scale the kerning value for. The units of the scale are
// pixels per Em unit.
//
// out - Pointer to write the horizontal scaled kerning value, if one is present
// in the font for the given left and right pair.
//
// Returns
//
// bool - whether or not a value was found.
bool fd_horizontal_kern(fontdue_font f, wchar_t left, wchar_t right, float px,
                        float *out);

// Retrieves the horizontal scaled kerning value for two adjacent glyph
// indicies.

// Arguments
//
// left - The glyph index on the left hand side of the pairing.
//
// right - The glyph index on the right hand side of the pairing.
//
// px - The size to scale the kerning value for. The units of the scale are
// pixels per Em unit.
//
// out - Pointer to write the horizontal scaled kerning value to, if one is
// present in the font for the given left and right pair.
//
// Returns
//
// bool - Whether or not a value was found.
bool fd_horizontal_kern_indexed(fontdue_font f, uint16_t left, uint16_t right,
                                float px, float *out);

// New line metrics for fonts that append characters to lines horizontally, and
// append new lines vertically (above or below the current line). out is only
// populated for fonts with the appropriate metrics, false is returned if none
// was found.
//
// Arguments:
//
// px - the size to scale the line metrics by. The
// units of the scale are pixels per Em unit.
bool fd_horizontal_line_metrics(fontdue_font f, float px, line_metrics_t *out);

// Finds the internal glyph index for the given character. If the character is
// not present in the font then 0 is returned.
uint16_t fd_lookup_glyph_index(fontdue_font f, wchar_t character);

// Retrieves the layout metrics for the given character. If the character isn’t
// present in the font, then the layout for the font’s default character is
// returned instead.
//
// Arguments:
//
// index - The character in the font to to generate the layout metrics for.
//
// px - The size to generate the layout metrics for the character at. Cannot be
// negative. The units of the scale are pixels per Em unit.
//
// Returns:
//
// metrics - Sizing and positioning metadata for the glyph.
metrics fd_metrics(fontdue_font f, wchar_t character, float px);

// Retrieves the layout metrics at the given index. You normally want to be
// using metrics(char, f32) instead, unless your glyphs are pre-indexed.

// Arguments:
//
// index - The glyph index in the font to to generate the layout metrics for.
// px - The size to generate the layout metrics for the glyph at. Cannot be
// negative. The units of the scale are pixels per Em unit.
//
// Returns:
//
// metrics - Sizing and positioning metadata for the glyph.
metrics fd_metrics_indexed(fontdue_font f, uint16_t index, float px);

// Returns the font’s face name if it has one. It is from Name ID 4 (Full Name)
// in the name table. See
// https://learn.microsoft.com/en-us/typography/opentype/spec/name#name-ids for
// more info.
const char *fd_name(fontdue_font f);

// Retrieves the layout metrics and rasterized bitmap for the given character.
// If the character isn’t present in the font, then the layout and bitmap for
// the font’s default character is returned instead.
//
// Arguments
//
// character - The character to rasterize.
//
// px - The size to render the character at. Cannot be negative. The units of
// the scale are pixels per Em unit.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Coverage vector for the glyph. Coverage is a linear scale
// where 0 represents 0% coverage of that pixel by the glyph and 255 represents
// 100% coverage. The vec starts at the top left corner of the glyph.
void fd_rasterize(fontdue_font f, uint32_t character, float px, metrics *,
                  uint8_t **out_data, size_t *out_size);

// Retrieves the layout rasterized bitmap for the given raster config. If the
// raster config’s character isn’t present in the font, then the layout and
// bitmap for the font’s default character’s raster is returned instead.
//
// Arguments
//
// config - The settings to render the character at.
//
// px - The size to render the character at. Cannot be negative. The units of
// the scale are pixels per Em unit.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Coverage vector for the glyph. Coverage is a linear scale
// where 0 represents 0% coverage of that pixel by the glyph and 255 represents
// 100% coverage. The vec starts at the top left corner of the glyph.
void fd_rasterize_config(fontdue_font f, glyph_raster_config_t cfg, metrics *,
                         uint8_t **out_data, size_t *out_size);

// Retrieves the layout rasterized bitmap for the given raster config. If the
// raster config’s character isn’t present in the font, then the layout and
// bitmap for the font’s default character’s raster is returned instead.
//
// Arguments
//
// config - The settings to render the character at.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Swizzled RGB coverage vector for the glyph. Coverage is
// a linear scale where 0 represents 0% coverage of that subpixel by the glyph
// and 255 represents 100% coverage. The vec starts at the top left corner of
// the glyph.
void fd_rasterize_config_subpixel(fontdue_font f, glyph_raster_config_t cfg,
                                  metrics *metrics, uint8_t **out_data,
                                  size_t *out_size);

// Retrieves the layout metrics and rasterized bitmap at the given index. You
// normally want to be using rasterize(char, f32) instead, unless your glyphs
// are pre-indexed.
//
// Arguments
//
// index - The glyph index in the font to rasterize.
//
// px - The size to render the character at. Cannot be negative. The units of
// the scale are pixels per Em unit.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Coverage vector for the glyph. Coverage is a linear
// scale where 0 represents 0% coverage of that pixel by the glyph and 255
// represents 100% coverage. The vec starts at the top left corner of the
// glyph.
void fd_rasterize_indexed(fontdue_font f, uint16_t index, float px, metrics *,
                          uint8_t **out_data, size_t *out_size);

// Retrieves the layout metrics and rasterized bitmap at the given index. You
// normally want to be using rasterize(char, f32) instead, unless your glyphs
// are pre-indexed.
//
// This will perform the operation with the width multiplied by 3, as to
// simulate subpixels. Taking these as RGB values will perform subpixel anti
// aliasing.
//
// Arguments
//
// character - The character to rasterize.
//
// px - The size to render the character at. Cannot be negative. The units of
// the scale are pixels per Em unit.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Swizzled RGB coverage vector for the glyph. Coverage is
// a linear scale where 0 represents 0% coverage of that subpixel by the glyph
// and 255 represents 100% coverage. The vec starts at the top left corner of
// the glyph.
void fd_rasterize_indexed_subpixel(fontdue_font f, uint16_t index, float px,
                                   metrics *, uint8_t **out_data,
                                   size_t *out_size);

// Retrieves the layout rasterized bitmap for the given raster config. If the
// raster config’s character isn’t present in the font, then the layout and
// bitmap for the font’s default character’s raster is returned instead.
//
// Arguments
//
// character - The character to rasterize.
//
// px - The size to render the character at. Cannot be negative. The units of
// the scale are pixels per Em unit.
//
// metrics - output for sizing and positioning
//
// out_data/out_size - Swizzled RGB coverage vector for the glyph. Coverage is
// a linear scale where 0 represents 0% coverage of that subpixel by the glyph
// and 255 represents 100% coverage. The vec starts at the top left corner of
// the glyph.
void fd_rasterize_subpixel(fontdue_font f, uint32_t character, float px,
                           metrics *metrics, uint8_t **out_data,
                           size_t *out_size);

// Calculates the glyph’s outline scale factor for a given px size. The units of
// the scale are pixels per Em unit.
float fd_scale_factor(fontdue_font f, float px);

// Gets the font’s units per em.
float fd_units_per_em(fontdue_font f);

// New line metrics for fonts that append characters to lines vertically, and
// append new lines horizontally (left or right of the current line). out is
// only populated for fonts with the appropriate metrics, false if it’s missing.
//
// Arguments
//
// px - The size to scale the line metrics by. The units of the scale are pixels
// per Em unit.
bool fd_vertical_line_metrics(fontdue_font f, float px, line_metrics_t *out);

#ifdef __cplusplus
}
#endif
