// Raw, C-like interface to the image crate.

#ifndef __IR_H
#define __IR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../utils/ioilib_rust.h"
#include <cstddef>
#include <cstdint>

// conflicting sources tell me these mythical platforms may or may not exist.
// so i'm just gonna say fuck it and put this here.
static_assert(sizeof(float) == 4,
              "Platforms where floats aren't 32-bit aren't supported");

/// A ffi compatible description of a sample buffer.
typedef struct ir_layout {
  /// The number of channels in the color representation of the image.
  uint8_t channels;
  /// Add this to an index to get to the sample in the next channel.
  size_t channel_stride;
  /// The width of the represented image.
  uint32_t width;
  /// Add this to an index to get to the next sample in x-direction.
  size_t width_stride;
  /// The height of the represented image.
  uint32_t height;
  /// Add this to an index to get to the next sample in y-direction.
  size_t height_stride;
} ir_layout;

typedef struct ir_image_extents {
  size_t a;
  size_t b;
  size_t c;
} ir_image_extents;

typedef struct ir_image_bounds {
  uint8_t a;
  uint32_t b;
  uint32_t c;
} ir_image_bounds;

typedef struct ir_image_strides {
  size_t a;
  size_t b;
  size_t c;
} ir_image_strides;

typedef enum ir_image_format {
  IR_IMAGE_FORMAT_PNG = 0,
  IR_IMAGE_FORMAT_JPEG,
  IR_IMAGE_FORMAT_GIF,
  IR_IMAGE_FORMAT_WEBP,
  IR_IMAGE_FORMAT_PNM,
  IR_IMAGE_FORMAT_TIFF,
  IR_IMAGE_FORMAT_TGA,
  IR_IMAGE_FORMAT_DDS,
  IR_IMAGE_FORMAT_BMP,
  IR_IMAGE_FORMAT_ICO,
  IR_IMAGE_FORMAT_HDR,
  IR_IMAGE_FORMAT_OPEN_EXR,
  IR_IMAGE_FORMAT_FARBFELD,
  IR_IMAGE_FORMAT_AVIF,
  IR_IMAGE_FORMAT_QOI,
  IR_IMAGE_FORMAT_PCX,
  IR_IMAGE_FORMAT_UNSUPPORTED,
} ir_image_format;

typedef enum ir_filter_type {
  IR_FILTER_TYPE_NEAREST = 0,
  IR_FILTER_TYPE_TRIANGLE,
  IR_FILTER_TYPE_CATMULL_ROM,
  IR_FILTER_TYPE_GAUSSIAN,
  IR_FILTER_TYPE_LANCZOS3,
} ir_filter_type;

typedef enum ir_color_type {
  IR_COLOR_TYPE_NONE = 0,
  IR_COLOR_TYPE_L8,
  IR_COLOR_TYPE_LA8,
  IR_COLOR_TYPE_RGB8,
  IR_COLOR_TYPE_RGBA8,
  IR_COLOR_TYPE_L16,
  IR_COLOR_TYPE_LA16,
  IR_COLOR_TYPE_RGB16,
  IR_COLOR_TYPE_RGBA16,
  IR_COLOR_TYPE_RGB32F,
  IR_COLOR_TYPE_RGBA32F,
} ir_color_type;

typedef enum ir_extended_color_type {
  IR_EXTENDED_COLOR_TYPE_NONE = 0,
  IR_EXTENDED_COLOR_TYPE_A8,
  IR_EXTENDED_COLOR_TYPE_L1,
  IR_EXTENDED_COLOR_TYPE_LA1,
  IR_EXTENDED_COLOR_TYPE_RGB1,
  IR_EXTENDED_COLOR_TYPE_RGBA1,
  IR_EXTENDED_COLOR_TYPE_L2,
  IR_EXTENDED_COLOR_TYPE_LA2,
  IR_EXTENDED_COLOR_TYPE_RGB2,
  IR_EXTENDED_COLOR_TYPE_RGBA2,
  IR_EXTENDED_COLOR_TYPE_L4,
  IR_EXTENDED_COLOR_TYPE_LA4,
  IR_EXTENDED_COLOR_TYPE_RGB4,
  IR_EXTENDED_COLOR_TYPE_RGBA4,
  IR_EXTENDED_COLOR_TYPE_L8,
  IR_EXTENDED_COLOR_TYPE_LA8,
  IR_EXTENDED_COLOR_TYPE_RGB8,
  IR_EXTENDED_COLOR_TYPE_RGBA8,
  IR_EXTENDED_COLOR_TYPE_L16,
  IR_EXTENDED_COLOR_TYPE_LA16,
  IR_EXTENDED_COLOR_TYPE_RGB16,
  IR_EXTENDED_COLOR_TYPE_RGBA16,
  IR_EXTENDED_COLOR_TYPE_BGR8,
  IR_EXTENDED_COLOR_TYPE_BGRA8,
  IR_EXTENDED_COLOR_TYPE_RGB32F,
  IR_EXTENDED_COLOR_TYPE_RGBA32F,
  IR_EXTENDED_COLOR_TYPE_CMYK8,
} ir_extended_color_type;

typedef union ir_samples {
  uint8_t *a;
  uint16_t *b;
  float *c;
} ir_samples;

typedef struct ir_image {
  ir_samples samples;
  size_t samples_len;
  ir_layout layout;
  ir_color_type ty;
} ir_image;

// CREATION FUNCTIONS

ir_image_format ir_guess_format(uint8_t *buf, size_t buf_size);

ir_image *ir_open(const char *path);

void ir_image_free(ir_image *);

#define ir_free(i) ioilib_rust_type_free(i)

ir_image *ir_load_from_memory(uint8_t *buf, size_t buf_size);
ir_image *ir_load_from_memory_with_format(uint8_t *buf, size_t buf_size,
                                          ir_image_format fmt);

ir_image *ir_image_blank(int width, int height);

void ir_save_buffer(const char *path, uint8_t *buf, size_t buf_size,
                    uint32_t width, uint32_t height,
                    ir_extended_color_type color_type);

void ir_save_buffer_with_format(const char *path, uint8_t *buf, size_t buf_size,
                                uint32_t width, uint32_t height,
                                ir_extended_color_type color_type,
                                ir_image_format fmt);

ir_image *ir_load_from_raw(uint32_t width, uint32_t height, uint8_t *buf,
                           size_t buf_size);

const char *ir_get_error();

// IMAGE METHODS

ir_image_bounds ir_image_get_bounds(ir_image *);
ir_image_extents ir_image_get_extents(ir_image *);
bool ir_image_fits(ir_image *, size_t);
bool ir_image_has_aliased_samples(ir_image *);
bool ir_image_in_bounds(ir_image *, uint8_t, uint32_t, uint32_t);
size_t ir_image_index(ir_image *, uint8_t, uint32_t, uint32_t);
size_t ir_image_min_length(ir_image *);
void ir_image_shrink_to(ir_image *, uint8_t, uint32_t, uint32_t);
ir_image_strides ir_image_strides_cwh(ir_image *);
void *ir_image_as_slice(ir_image *, size_t *);
void *ir_image_image_slice(ir_image *, size_t *);

bool ir_image_get_sample_u8(ir_image *, uint8_t, uint32_t, uint32_t, uint8_t *);
bool ir_image_get_sample_u16(ir_image *, uint8_t, uint32_t, uint32_t,
                             uint16_t *);
bool ir_image_get_sample_f32(ir_image *, uint8_t, uint32_t, uint32_t, float *);

ir_image *ir_image_resize(ir_image *, uint32_t, uint32_t, ir_filter_type);

#ifdef __cplusplus
}
#endif

#endif
