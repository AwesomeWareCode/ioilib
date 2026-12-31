#![allow(non_camel_case_types)]
#![allow(non_snake_case)]

mod image_impl;
mod utils;

use image::flat::SampleLayout as ir_layout;
use image::{DynamicImage, FlatSamples, ImageBuffer, ImageFormat::*, Pixel, Rgba};
use spin::Mutex;
use std::ffi::{CStr, CString};
use std::ptr::null_mut;
use std::sync::LazyLock;
use utils::{
    ext_col_type_ffi_to_real, image_format_ffi_to_real, image_to_ffi, ir_color_type_to_real,
};

static ERR_STR: LazyLock<Mutex<CString>> =
    LazyLock::new(|| Mutex::new(CString::new(String::new()).unwrap()));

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
#[derive(Clone, Copy)]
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
pub enum ir_filter_type {
    IR_FILTER_TYPE_NEAREST,
    IR_FILTER_TYPE_TRIANGLE,
    IR_FILTER_TYPE_CATMULL_ROM,
    IR_FILTER_TYPE_GAUSSIAN,
    IR_FILTER_TYPE_LANCZOS3,
}

#[repr(C)]
pub union ir_samples {
    a: *mut u8,
    b: *mut u16,
    c: *mut f32,
}

pub struct ir_image {
    pub width: u32,
    pub height: u32,
    samples: ir_samples,
    samples_len: usize,
    layout: ir_layout,
    ty: ir_color_type,
}

impl ir_image {
    pub fn to_real_u8(&mut self) -> FlatSamples<&mut [u8]> {
        let samples: &mut [u8] =
            unsafe { std::slice::from_raw_parts_mut(self.samples.a, self.samples_len) };

        FlatSamples {
            samples: samples,
            layout: self.layout,
            color_hint: ir_color_type_to_real(self.ty),
        }
    }
    fn to_real_u16(&mut self) -> FlatSamples<&mut [u16]> {
        let samples: &mut [u16] =
            unsafe { std::slice::from_raw_parts_mut(self.samples.b, self.samples_len) };

        FlatSamples {
            samples: samples,
            layout: self.layout,
            color_hint: ir_color_type_to_real(self.ty),
        }
    }
    fn to_real_f32(&mut self) -> FlatSamples<&mut [f32]> {
        let samples: &mut [f32] =
            unsafe { std::slice::from_raw_parts_mut(self.samples.c, self.samples_len) };

        FlatSamples {
            samples: samples,
            layout: self.layout,
            color_hint: ir_color_type_to_real(self.ty),
        }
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
pub extern "C" fn ir_load_from_raw(
    width: u32,
    height: u32,
    buf: *mut u8,
    buf_size: usize,
) -> *mut ir_image {
    let buf = unsafe { std::slice::from_raw_parts(buf, buf_size) };
    if let Some(ib) = ImageBuffer::<Rgba<u8>, Vec<u8>>::from_raw(width, height, buf.to_vec()) {
        let im = DynamicImage::ImageRgba8(ib);
        return image_to_ffi(Ok(im));
    } else {
        return null_mut();
    };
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
        *ERR_STR.lock() = CString::new(err.to_string()).unwrap();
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
        *ERR_STR.lock() = CString::new(err.to_string()).unwrap();
    };
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_blank(width: u32, height: u32) -> *mut ir_image {
    image_to_ffi(Ok(DynamicImage::ImageRgba8(ImageBuffer::from_fn(
        width,
        height,
        |_w, _h| *Rgba::from_slice(&[0, 0, 0, 255]),
    ))))
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_get_error() -> *const i8 {
    ERR_STR.lock().as_ptr()
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_free(i: *mut ir_image) {
    let _ = unsafe { Box::from_raw(i) };
}
