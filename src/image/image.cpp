#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "ir.h"
#include <cassert>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <ioilib/utils/panic.hpp>
#include <ios>
#include <iostream>

uint8_t Image::channels() { return this->inner->layout.channels; };
size_t Image::channel_stride() { return this->inner->layout.channel_stride; };
uint32_t Image::width() { return this->inner->layout.width; };
size_t Image::width_stride() { return this->inner->layout.width_stride; };
uint32_t Image::height() { return this->inner->layout.height; };
size_t Image::height_stride() { return this->inner->layout.height_stride; };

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
  // #ifndef IOILIB_WEB
  Image im = Image();
  im.inner = ir_open(file.c_str());
  if (!im.inner) {
    panic("Image::from_file error on {}: {}", file.c_str(), ir_get_error());
  }
  return im;
  // #endif
  //
  // /* Rust doesn't like loading files on WASI so we'll load it here instead */
  // #ifdef IOILIB_WEB
  //   std::ifstream f(file, std::ios::binary | std::ios::ate);
  //
  //   f.seekg(0, std::ios::end);
  //   std::streamsize size = f.tellg();
  //   f.seekg(0, std::ios::beg);
  //
  //   std::vector<uint8_t> buffer;
  //   buffer.resize(size);
  //   if (f.read((char *)buffer.data(), size)) {
  //     return Image::from_mem(buffer, guess_format(buffer));
  //   } else {
  //     panic("Image::from_file error on {}: couldn't read file: {}",
  //     file.c_str(),
  //           strerror(errno));
  //   }
  // #endif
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

  im.inner = ir_load_from_memory(data.data(), data.size());
  if (!im.inner) {
    panic("Image::from_mem error: {}", ir_get_error());
  }
  return im;
};

Image Image::from_raw(uint32_t width, uint32_t height,
                      std::vector<uint8_t> data) {
  Image im;
  im.inner = ir_load_from_raw(width, height, data.data(), data.size());
  if (!im.inner) {
    panic("Image::from_raw error: Buffer not big enough (width {}, height {})",
          width, height);
  }
  return im;
}

Image Image::blank(int width, int height) {
  Image im = Image();

  im.inner = ir_image_blank(width, height);
  if (!im.inner) {
    panic("Image::blank error: {} (width {}, height {})", ir_get_error(), width,
          height);
  }

  return im;
}

Image::Bounds Image::bounds() {
  auto bounds = ir_image_get_bounds(this->inner);
  return Image::Bounds({.a = bounds.a, .b = bounds.b, .c = bounds.c});
};
Image::Extents Image::extents() {
  auto extents = ir_image_get_extents(this->inner);
  return Image::Extents({.a = extents.a, .b = extents.b, .c = extents.c});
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
  return Image::Strides({.a = strides.a, .b = strides.b, .c = strides.c});
};

uint8_t Image::get_sample(uint8_t channel, uint32_t x, uint32_t y) {

  uint8_t res = 0;
  if (ir_image_get_sample_u8(this->inner, channel, x, y, &res)) {
    return res;
  } else {
    return 0;
  };
};

std::vector<uint8_t> Image::as_slice() {
  size_t out = 0;
  auto arr = ir_image_as_slice(this->inner, &out);
  auto vec = std::vector<uint8_t>((uint8_t *)arr, (uint8_t *)arr + out);
  // if (arr)
  // ioilib_rust_type_free(arr);
  return vec;
}

// Return the portion of the buffer that holds sample values.
// This may fail when the coordinates in this image are either out-of-bounds
// of the underlying buffer or can not be represented. Note that the slice may
// have holes that do not correspond to any sample in the image represented by
// it.
std::vector<uint8_t> Image::image_slice() {
  size_t out = 0;
  auto arr = ir_image_image_slice(this->inner, &out);
  assert(arr);
  if (arr != NULL) {
    auto vec = std::vector<uint8_t>((uint8_t *)arr, (uint8_t *)arr + out);
    ir_free(arr);
    return vec;
  } else {
    panic("ERROR GETTING IMAGE SLICE: {}", ir_get_error());
  }
};
Image Image::resize(uint32_t width, uint32_t height, ImageFilterType filter) {
  Image im;
  im.inner =
      ir_image_resize(this->inner, width, height, (ir_filter_type)filter);
  assert(im.inner);
  return im;
}

Image::~Image() { ir_image_free(this->inner); }

void Image::save(std::string path) {
  auto buf = this->image_slice();

  ir_save_buffer(path.c_str(), buf.data(), buf.size(), this->width(),
                 this->height(), IR_EXTENDED_COLOR_TYPE_RGBA8);
}
