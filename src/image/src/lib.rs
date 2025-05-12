#![allow(non_camel_case_types)]
#![allow(non_snake_case)]

use std::ffi::CStr;
use std::ptr::null_mut;

use image::ExtendedColorType;
use image::{ColorType, DynamicImage, FlatSamples, flat::SampleLayout as ir_layout};
use image::{
    ImageError,
    ImageFormat::{self, *},
};
use parking_lot::Mutex;

static ERR_STR: Mutex<String> = Mutex::new(String::new());

#[repr(C)]
pub enum ir_image_format {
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
}

#[repr(C)]
pub enum ir_color_type {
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
}

#[repr(C)]
pub enum ir_extended_color_type {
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
}

#[repr(C)]
pub union ir_samples {
    a: *mut u8,
    b: *mut u16,
    c: *mut f32,
}

#[repr(C)]
pub struct ir_image {
    samples: ir_samples,
    layout: ir_layout,
    ty: ir_color_type,
}

fn color_type_to_ffi(col_type: Option<ColorType>) -> ir_color_type {
    match col_type {
        Some(a) => match a {
            image::ColorType::L8 => ir_color_type::IR_COLOR_TYPE_L8,
            image::ColorType::La8 => ir_color_type::IR_COLOR_TYPE_LA8,
            image::ColorType::Rgb8 => ir_color_type::IR_COLOR_TYPE_RGB8,
            image::ColorType::Rgba8 => ir_color_type::IR_COLOR_TYPE_RGBA8,
            image::ColorType::L16 => ir_color_type::IR_COLOR_TYPE_L16,
            image::ColorType::La16 => ir_color_type::IR_COLOR_TYPE_LA16,
            image::ColorType::Rgb16 => ir_color_type::IR_COLOR_TYPE_RGB16,
            image::ColorType::Rgba16 => ir_color_type::IR_COLOR_TYPE_RGBA16,
            image::ColorType::Rgb32F => ir_color_type::IR_COLOR_TYPE_RGB32F,
            image::ColorType::Rgba32F => ir_color_type::IR_COLOR_TYPE_RGBA32F,
            _ => ir_color_type::IR_COLOR_TYPE_NONE,
        },
        None => ir_color_type::IR_COLOR_TYPE_NONE,
    }
}

fn flat_samples_to_image_u8(img: FlatSamples<&[u8]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            a: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut u8,
        },
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

fn flat_samples_to_image_u16(img: FlatSamples<&[u16]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            b: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut u16,
        },
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

fn flat_samples_to_image_f32(img: FlatSamples<&[f32]>) -> ir_image {
    ir_image {
        samples: ir_samples {
            c: Box::leak(Box::new(img.samples.to_vec())).as_mut_ptr() as *mut f32,
        },
        layout: img.layout,
        ty: color_type_to_ffi(img.color_hint),
    }
}

fn image_to_ffi(img: Result<DynamicImage, ImageError>) -> *mut ir_image {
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

fn ext_col_type_ffi_to_real(color_type: ir_extended_color_type) -> ExtendedColorType {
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

fn image_format_ffi_to_real(fmt: ir_image_format) -> ImageFormat {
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

#[unsafe(no_mangle)]
pub extern "C" fn ir_guess_format(buf: *mut u8, buf_size: usize) -> ir_image_format {
    match image::guess_format(unsafe { std::slice::from_raw_parts(buf, buf_size) }) {
        Ok(a) => match a {
            Png => ir_image_format::IR_IMAGE_FORMAT_PNG,
            Jpeg => ir_image_format::IR_IMAGE_FORMAT_JPEG,
            Gif => ir_image_format::IR_IMAGE_FORMAT_GIF,
            WebP => ir_image_format::IR_IMAGE_FORMAT_WEBP,
            Pnm => ir_image_format::IR_IMAGE_FORMAT_PNM,
            Tiff => ir_image_format::IR_IMAGE_FORMAT_TIFF,
            Tga => ir_image_format::IR_IMAGE_FORMAT_TGA,
            Dds => ir_image_format::IR_IMAGE_FORMAT_DDS,
            Bmp => ir_image_format::IR_IMAGE_FORMAT_BMP,
            Ico => ir_image_format::IR_IMAGE_FORMAT_ICO,
            Hdr => ir_image_format::IR_IMAGE_FORMAT_HDR,
            OpenExr => ir_image_format::IR_IMAGE_FORMAT_OPEN_EXR,
            Farbfeld => ir_image_format::IR_IMAGE_FORMAT_FARBFELD,
            Avif => ir_image_format::IR_IMAGE_FORMAT_AVIF,
            Qoi => ir_image_format::IR_IMAGE_FORMAT_QOI,
            Pcx => ir_image_format::IR_IMAGE_FORMAT_PCX,
            _ => ir_image_format::IR_IMAGE_FORMAT_UNSUPPORTED,
        },
        Err(_) => ir_image_format::IR_IMAGE_FORMAT_UNSUPPORTED,
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_open(path: *const i8) -> *mut ir_image {
    let st = unsafe { CStr::from_ptr(path) }.to_str().unwrap();
    image_to_ffi(image::open(st))
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_load_from_memory(buf: *mut u8, buf_size: usize) -> *mut ir_image {
    let buf = unsafe { std::slice::from_raw_parts(buf, buf_size) };
    image_to_ffi(image::load_from_memory(buf))
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_load_from_memory_with_format(
    buf: *mut u8,
    buf_size: usize,
    fmt: ir_image_format,
) -> *mut ir_image {
    let fmt = image_format_ffi_to_real(fmt);
    let buf = unsafe { std::slice::from_raw_parts(buf, buf_size) };
    image_to_ffi(image::load_from_memory_with_format(buf, fmt))
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_save_buffer(
    path: *const i8,
    buf: *mut u8,
    buf_size: usize,
    width: u32,
    height: u32,
    color_type: ir_extended_color_type,
) {
    let st = unsafe { CStr::from_ptr(path) }.to_str().unwrap();
    let buf = unsafe { std::slice::from_raw_parts(buf, buf_size) };

    let col_type = ext_col_type_ffi_to_real(color_type);

    if let Err(err) = image::save_buffer(st, buf, width, height, col_type) {
        *ERR_STR.lock() = err.to_string();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_save_buffer_with_format(
    path: *const i8,
    buf: *mut u8,
    buf_size: usize,
    width: u32,
    height: u32,
    color_type: ir_extended_color_type,
    fmt: ir_image_format,
) {
    let st = unsafe { CStr::from_ptr(path) }.to_str().unwrap();
    let buf = unsafe { std::slice::from_raw_parts(buf, buf_size) };

    let col_type = ext_col_type_ffi_to_real(color_type);

    let fmt = image_format_ffi_to_real(fmt);

    if let Err(err) = image::save_buffer_with_format(st, buf, width, height, col_type, fmt) {
        *ERR_STR.lock() = err.to_string();
    };
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_get_error() -> *const u8 {
    ERR_STR.lock().as_ptr()
}
