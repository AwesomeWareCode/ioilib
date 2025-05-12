use std::ptr::null_mut;

use image::{ColorType, DynamicImage, ExtendedColorType, FlatSamples, ImageError, ImageFormat};

use crate::{
    ERR_STR, ir_color_type, ir_extended_color_type, ir_image, ir_image_format, ir_samples,
};

pub fn color_type_to_ffi(col_type: Option<ColorType>) -> ir_color_type {
    match col_type {
        Some(a) => match a {
            ColorType::L8 => ir_color_type::IR_COLOR_TYPE_L8,
            ColorType::La8 => ir_color_type::IR_COLOR_TYPE_LA8,
            ColorType::Rgb8 => ir_color_type::IR_COLOR_TYPE_RGB8,
            ColorType::Rgba8 => ir_color_type::IR_COLOR_TYPE_RGBA8,
            ColorType::L16 => ir_color_type::IR_COLOR_TYPE_L16,
            ColorType::La16 => ir_color_type::IR_COLOR_TYPE_LA16,
            ColorType::Rgb16 => ir_color_type::IR_COLOR_TYPE_RGB16,
            ColorType::Rgba16 => ir_color_type::IR_COLOR_TYPE_RGBA16,
            ColorType::Rgb32F => ir_color_type::IR_COLOR_TYPE_RGB32F,
            ColorType::Rgba32F => ir_color_type::IR_COLOR_TYPE_RGBA32F,
            _ => ir_color_type::IR_COLOR_TYPE_NONE,
        },
        None => ir_color_type::IR_COLOR_TYPE_NONE,
    }
}

pub fn ir_color_type_to_real(col_type: ir_color_type) -> Option<ColorType> {
    match col_type {
        ir_color_type::IR_COLOR_TYPE_NONE => None,
        ir_color_type::IR_COLOR_TYPE_L8 => Some(ColorType::L8),
        ir_color_type::IR_COLOR_TYPE_LA8 => Some(ColorType::La8),
        ir_color_type::IR_COLOR_TYPE_RGB8 => Some(ColorType::Rgb8),
        ir_color_type::IR_COLOR_TYPE_RGBA8 => Some(ColorType::Rgba8),
        ir_color_type::IR_COLOR_TYPE_L16 => Some(ColorType::La8),
        ir_color_type::IR_COLOR_TYPE_LA16 => Some(ColorType::La16),
        ir_color_type::IR_COLOR_TYPE_RGB16 => Some(ColorType::Rgb16),
        ir_color_type::IR_COLOR_TYPE_RGBA16 => Some(ColorType::Rgba16),
        ir_color_type::IR_COLOR_TYPE_RGB32F => Some(ColorType::Rgb32F),
        ir_color_type::IR_COLOR_TYPE_RGBA32F => Some(ColorType::Rgba32F),
    }
}

pub fn flat_samples_to_image_u8(img: FlatSamples<&[u8]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            a: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut u8,
        },
        samples_len: img.samples.len(),
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

pub fn flat_samples_to_image_u16(img: FlatSamples<&[u16]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            b: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut u16,
        },
        samples_len: img.samples.len(),
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

pub fn flat_samples_to_image_f32(img: FlatSamples<&[f32]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            c: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut f32,
        },
        samples_len: img.samples.len(),
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

pub fn image_to_ffi(img: Result<DynamicImage, ImageError>) -> *mut ir_image {
    match img {
        Ok(a) => match a {
            DynamicImage::ImageLuma8(a) => {
                Box::leak(Box::new(flat_samples_to_image_u8(a.as_flat_samples())))
            }
            DynamicImage::ImageLumaA8(a) => {
                Box::leak(Box::new(flat_samples_to_image_u8(a.as_flat_samples())))
            }
            DynamicImage::ImageRgb8(a) => {
                Box::leak(Box::new(flat_samples_to_image_u8(a.as_flat_samples())))
            }
            DynamicImage::ImageRgba8(a) => {
                Box::leak(Box::new(flat_samples_to_image_u8(a.as_flat_samples())))
            }
            DynamicImage::ImageLuma16(a) => {
                Box::leak(Box::new(flat_samples_to_image_u16(a.as_flat_samples())))
            }
            DynamicImage::ImageLumaA16(a) => {
                Box::leak(Box::new(flat_samples_to_image_u16(a.as_flat_samples())))
            }
            DynamicImage::ImageRgb16(a) => {
                Box::leak(Box::new(flat_samples_to_image_u16(a.as_flat_samples())))
            }
            DynamicImage::ImageRgba16(a) => {
                Box::leak(Box::new(flat_samples_to_image_u16(a.as_flat_samples())))
            }
            DynamicImage::ImageRgb32F(a) => {
                Box::leak(Box::new(flat_samples_to_image_f32(a.as_flat_samples())))
            }
            DynamicImage::ImageRgba32F(a) => {
                Box::leak(Box::new(flat_samples_to_image_f32(a.as_flat_samples())))
            }
            _ => {
                *ERR_STR.lock() = String::from("Returned DynamicImage has unknown format");
                null_mut()
            }
        },
        Err(err) => {
            *ERR_STR.lock() = err.to_string();
            null_mut()
        }
    }
}

pub fn ext_col_type_ffi_to_real(color_type: ir_extended_color_type) -> ExtendedColorType {
    match color_type {
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_NONE => ExtendedColorType::Unknown(0),
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_A8 => ExtendedColorType::A8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_L1 => ExtendedColorType::L1,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_LA1 => ExtendedColorType::La1,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB1 => ExtendedColorType::Rgb1,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA1 => ExtendedColorType::Rgba1,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_L2 => ExtendedColorType::L2,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_LA2 => ExtendedColorType::La2,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB2 => ExtendedColorType::Rgb2,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA2 => ExtendedColorType::Rgba2,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_L4 => ExtendedColorType::L4,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_LA4 => ExtendedColorType::La4,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB4 => ExtendedColorType::Rgb4,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA4 => ExtendedColorType::Rgba4,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_L8 => ExtendedColorType::L8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_LA8 => ExtendedColorType::La8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB8 => ExtendedColorType::Rgb8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA8 => ExtendedColorType::Rgba8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_L16 => ExtendedColorType::L16,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_LA16 => ExtendedColorType::La16,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB16 => ExtendedColorType::Rgb16,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA16 => ExtendedColorType::Rgba16,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_BGR8 => ExtendedColorType::Bgr8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_BGRA8 => ExtendedColorType::Bgra8,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGB32F => ExtendedColorType::Rgb32F,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_RGBA32F => ExtendedColorType::Rgba32F,
        ir_extended_color_type::IR_EXTENDED_COLOR_TYPE_CMYK8 => ExtendedColorType::Cmyk8,
    }
}

pub fn image_format_ffi_to_real(fmt: ir_image_format) -> ImageFormat {
    match fmt {
        ir_image_format::IR_IMAGE_FORMAT_PNG => ImageFormat::Png,
        ir_image_format::IR_IMAGE_FORMAT_JPEG => ImageFormat::Jpeg,
        ir_image_format::IR_IMAGE_FORMAT_GIF => ImageFormat::Gif,
        ir_image_format::IR_IMAGE_FORMAT_WEBP => ImageFormat::WebP,
        ir_image_format::IR_IMAGE_FORMAT_PNM => ImageFormat::Pnm,
        ir_image_format::IR_IMAGE_FORMAT_TIFF => ImageFormat::Tiff,
        ir_image_format::IR_IMAGE_FORMAT_TGA => ImageFormat::Tga,
        ir_image_format::IR_IMAGE_FORMAT_DDS => ImageFormat::Dds,
        ir_image_format::IR_IMAGE_FORMAT_BMP => ImageFormat::Bmp,
        ir_image_format::IR_IMAGE_FORMAT_ICO => ImageFormat::Ico,
        ir_image_format::IR_IMAGE_FORMAT_HDR => ImageFormat::Hdr,
        ir_image_format::IR_IMAGE_FORMAT_OPEN_EXR => ImageFormat::OpenExr,
        ir_image_format::IR_IMAGE_FORMAT_FARBFELD => ImageFormat::Farbfeld,
        ir_image_format::IR_IMAGE_FORMAT_AVIF => ImageFormat::Avif,
        ir_image_format::IR_IMAGE_FORMAT_QOI => ImageFormat::Qoi,
        ir_image_format::IR_IMAGE_FORMAT_PCX => ImageFormat::Pcx,
        ir_image_format::IR_IMAGE_FORMAT_UNSUPPORTED => unimplemented!(),
    }
}
