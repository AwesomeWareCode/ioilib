#pragma once

#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "ir.h"

int Image::width() { return this->inner->layout.width; };
int Image::height() { return this->inner->layout.height; };
PixelFormat Image::format() {
  switch (this->inner->ty) {
  case IR_COLOR_TYPE_NONE:
  case IR_COLOR_TYPE_L8:
    return PixelFormat::R8_UINT;
  case IR_COLOR_TYPE_RGB8:
    return PixelFormat::R8G8B8_UINT;
  case IR_COLOR_TYPE_RGBA8:
    return PixelFormat::R8G8B8A8_UINT;
  case IR_COLOR_TYPE_L16:
    return PixelFormat::R16_UINT;
  case IR_COLOR_TYPE_RGB16:
    return PixelFormat::R16G16B16_UINT;
  case IR_COLOR_TYPE_RGBA16:
    return PixelFormat::R16G16B16A16_UINT;
  case IR_COLOR_TYPE_RGB32F:
    return PixelFormat::R32G32B32_SFLOAT;
  case IR_COLOR_TYPE_RGBA32F:
    return PixelFormat::R32G32B32A32_SFLOAT;
  case IR_COLOR_TYPE_LA8:
  case IR_COLOR_TYPE_LA16:
    panic("Greyscale with alpha not supported");
  default:
    panic("Image has unknown format");
  };
};

Image Image::from_file(std::string file) {
  Image im = Image();
  im.inner = ir_open(file.c_str());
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
  }

  im.inner = ir_load_from_memory_with_format(data.data(), data.size(), fmt);

  return im;
};