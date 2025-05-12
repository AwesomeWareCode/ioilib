// Raw, C-like interface to the image crate.

#ifndef __IR_H
#define __IR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <cstddef>
#include <cstdint>

// conflicting sources tell me these mythical platforms may or may not exist.
// so i'm just gonna say fuck it and put this here.
static_assert(sizeof(float) == 4,
              "Platforms where floats aren't 32-bit aren't supported");

/// A ffi compatible description of a sample buffer.
struct ir_layout {
  /// The number of channels in the color representation of the image.
  uint8_t samples;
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
};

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
  ir_layout layout;
  ir_color_type ty;
} ir_image;

ir_image_format ir_guess_format(unsigned char *buf, size_t buf_size);

ir_image *ir_open(const char *path);

ir_image *ir_load_from_memory_with_format(unsigned char *buf, size_t buf_size,
                                          ir_image_format fmt);

void ir_save_buffer(const char *path, unsigned char *buf, size_t buf_size,
                    uint32_t width, uint32_t height,
                    ir_extended_color_type color_type);

void ir_save_buffer_with_format(const char *path, unsigned char *buf,
                                size_t buf_size, uint32_t width,
                                uint32_t height,
                                ir_extended_color_type color_type,
                                ir_image_format fmt);

const char *ir_get_error();

#ifdef __cplusplus
}
#endif

#endif
