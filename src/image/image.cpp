#pragma once

#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "ir.h"
#include <stdexcept>

uint8_t Image::channels() { return this->inner->layout.channels; };
size_t Image::channel_stride() { return this->inner->layout.channel_stride; };
uint32_t Image::width() { return this->inner->layout.width; };
size_t Image::width_stride() { return this->inner->layout.width_stride; };
uint32_t Image::height() { return this->inner->layout.height; };
size_t Image::height_stride() { return this->inner->layout.height_stride; };

// PixelFormat Image::format() {
//   switch (this->inner->ty) {
//   case IR_COLOR_TYPE_NONE:
//   case IR_COLOR_TYPE_L8:
//     return PixelFormat::R8_UINT;
//   case IR_COLOR_TYPE_RGB8:
//     return PixelFormat::R8G8B8_UINT;
//   case IR_COLOR_TYPE_RGBA8:
//     return PixelFormat::R8G8B8A8_SRGB;
//   case IR_COLOR_TYPE_L16:
//     return PixelFormat::R16_UINT;
//   case IR_COLOR_TYPE_RGB16:
//     return PixelFormat::R16G16B16_UINT;
//   case IR_COLOR_TYPE_RGBA16:
//     return PixelFormat::R16G16B16A16_UINT;
//   case IR_COLOR_TYPE_RGB32F:
//     return PixelFormat::R32G32B32_SFLOAT;
//   case IR_COLOR_TYPE_RGBA32F:
//     return PixelFormat::R32G32B32A32_SFLOAT;
//   case IR_COLOR_TYPE_LA8:
//   case IR_COLOR_TYPE_LA16:
//     panic("Greyscale with alpha not supported");
//   default:
//     panic("Image has unknown format");
//   };
// };

ImageFormat Image::guess_format(std::vector<uint8_t> data) {
  ir_image_format format = ir_guess_format(data.data(), data.size());
  switch (format) {
  case IR_IMAGE_FORMAT_PNG:
    return ImageFormat::Png;
  case IR_IMAGE_FORMAT_JPEG:
    return ImageFormat::Jpeg;
  case IR_IMAGE_FORMAT_GIF:
    return ImageFormat::Gif;
  case IR_IMAGE_FORMAT_WEBP:
    return ImageFormat::WebP;
  case IR_IMAGE_FORMAT_PNM:
    return ImageFormat::Pnm;
  case IR_IMAGE_FORMAT_TIFF:
    return ImageFormat::Tiff;
  case IR_IMAGE_FORMAT_TGA:
    return ImageFormat::Tga;
  case IR_IMAGE_FORMAT_DDS:
    return ImageFormat::Dds;
  case IR_IMAGE_FORMAT_BMP:
    return ImageFormat::Bmp;
  case IR_IMAGE_FORMAT_ICO:
    return ImageFormat::Ico;
  case IR_IMAGE_FORMAT_HDR:
    return ImageFormat::Hdr;
  case IR_IMAGE_FORMAT_OPEN_EXR:
    return ImageFormat::OpenExr;
  case IR_IMAGE_FORMAT_FARBFELD:
    return ImageFormat::Farbfeld;
  case IR_IMAGE_FORMAT_AVIF:
    return ImageFormat::Avif;
  case IR_IMAGE_FORMAT_QOI:
    return ImageFormat::Qoi;
  case IR_IMAGE_FORMAT_PCX:
    return ImageFormat::Pcx;
  case IR_IMAGE_FORMAT_UNSUPPORTED:
    return ImageFormat::Unsupported;
  }
}

Image Image::from_file(std::string file) {
  Image im = Image();
  im.inner = ir_open(file.c_str());
  if (!im.inner) {
    println("IMAGE LOADING ERROR: {}", ir_get_error());
    throw std::runtime_error("");
  }
  return im;
};
Image Image::from_mem(std::vector<uint8_t> data, ImageFormat fmt_) {
  Image im = Image();

  ir_image_format fmt;
  switch (fmt_) {
  case ImageFormat::Png:
    fmt = IR_IMAGE_FORMAT_PNG;
    break;
  case ImageFormat::Jpeg:
    fmt = IR_IMAGE_FORMAT_JPEG;
    break;
  case ImageFormat::Gif:
    fmt = IR_IMAGE_FORMAT_GIF;
    break;
  case ImageFormat::WebP:
    fmt = IR_IMAGE_FORMAT_WEBP;
    break;
  case ImageFormat::Pnm:
    fmt = IR_IMAGE_FORMAT_PNM;
    break;
  case ImageFormat::Tiff:
    fmt = IR_IMAGE_FORMAT_TIFF;
    break;
  case ImageFormat::Tga:
    fmt = IR_IMAGE_FORMAT_TGA;
    break;
  case ImageFormat::Dds:
    fmt = IR_IMAGE_FORMAT_DDS;
    break;
  case ImageFormat::Bmp:
    fmt = IR_IMAGE_FORMAT_BMP;
    break;
  case ImageFormat::Ico:
    fmt = IR_IMAGE_FORMAT_ICO;
    break;
  case ImageFormat::Hdr:
    fmt = IR_IMAGE_FORMAT_HDR;
    break;
  case ImageFormat::OpenExr:
    fmt = IR_IMAGE_FORMAT_OPEN_EXR;
    break;
  case ImageFormat::Farbfeld:
    fmt = IR_IMAGE_FORMAT_FARBFELD;
    break;
  case ImageFormat::Avif:
    fmt = IR_IMAGE_FORMAT_AVIF;
    break;
  case ImageFormat::Qoi:
    fmt = IR_IMAGE_FORMAT_QOI;
    break;
  case ImageFormat::Pcx:
    fmt = IR_IMAGE_FORMAT_PCX;
    break;
  case ImageFormat::Unsupported:
    fmt = IR_IMAGE_FORMAT_UNSUPPORTED;
    break;
  }

  im.inner = ir_load_from_memory_with_format(data.data(), data.size(), fmt);
  if (!im.inner) {
    println("IMAGE LOADING ERROR: {}", ir_get_error());
    throw std::runtime_error("");
  }
  return im;
};

Image Image::blank(int width, int height) {
  Image im = Image();

  im.inner = ir_image_blank(width, height);
  if (!im.inner) {
    println("IMAGE LOADING ERROR: {}", ir_get_error());
    throw std::runtime_error("");
  }

  return im;
}

Image::Bounds Image::bounds() {
  auto bounds = ir_image_get_bounds(this->inner);
  return (Image::Bounds){.a = bounds.a, .b = bounds.b, .c = bounds.c};
};
Image::Extents Image::extents() {
  auto extents = ir_image_get_extents(this->inner);
  return (Image::Extents){.a = extents.a, .b = extents.b, .c = extents.c};
};
bool Image::fits(size_t len) { return ir_image_fits(this->inner, len); };
bool Image::has_aliased_samples() {
  return ir_image_has_aliased_samples(this->inner);
};
bool Image::in_bounds(uint8_t channel, uint32_t x, uint32_t y) {
  return ir_image_in_bounds(this->inner, channel, x, y);
};
size_t Image::index(uint8_t channel, uint32_t x, uint32_t y) {
  return ir_image_index(this->inner, channel, x, y);
};
size_t Image::min_length() { return ir_image_min_length(this->inner); };
void Image::shrink_to(uint8_t channel, uint32_t x, uint32_t y) {
  ir_image_shrink_to(this->inner, channel, x, y);
};
Image::Strides Image::strides_cwh() {
  auto strides = ir_image_strides_cwh(this->inner);
  return (Image::Strides){.a = strides.a, .b = strides.b, .c = strides.c};
};
void *Image::_as_slice(size_t *len) {
  return ir_image_as_slice(this->inner, len);
};
void *Image::_image_slice(size_t *len) {
  return ir_image_image_slice(this->inner, len);
};

bool Image::get_sample_u8(uint8_t channel, uint32_t x, uint32_t y,
                          uint8_t *res) {
  return ir_image_get_sample_u8(this->inner, channel, x, y, res);
};
bool Image::get_sample_u16(uint8_t channel, uint32_t x, uint32_t y,
                           uint16_t *res) {
  return ir_image_get_sample_u16(this->inner, channel, x, y, res);
};
bool Image::get_sample_f32(uint8_t channel, uint32_t x, uint32_t y,
                           float *res) {
  return ir_image_get_sample_f32(this->inner, channel, x, y, res);
};

std::vector<uint8_t> Image::as_slice() {
  size_t out = 0;
  auto arr = this->_as_slice(&out);
  return std::vector<uint8_t>((uint8_t *)arr, (uint8_t *)arr + out);
}

// Return the portion of the buffer that holds sample values.
// This may fail when the coordinates in this image are either out-of-bounds
// of the underlying buffer or can not be represented. Note that the slice may
// have holes that do not correspond to any sample in the image represented by
// it.
std::vector<uint8_t> Image::image_slice() {
  size_t out = 0;
  auto arr = this->_image_slice(&out);
  return std::vector<uint8_t>((uint8_t *)arr, (uint8_t *)arr + out);
};

Image::~Image() { ir_free(this->inner); }