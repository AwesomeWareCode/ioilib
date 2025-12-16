use std::{os::raw::c_void, ptr::null_mut};

use image::{DynamicImage, ImageBuffer, Rgba, imageops::FilterType};

use crate::image::{ir_color_type, ir_filter_type, ir_image, utils::image_to_ffi};

#[repr(C)]
pub struct ir_image_extents {
    a: usize,
    b: usize,
    c: usize,
}

impl ir_image_extents {
    pub fn new(h: (usize, usize, usize)) -> Self {
        Self {
            a: h.0,
            b: h.1,
            c: h.2,
        }
    }
}

#[repr(C)]
pub struct ir_image_bounds {
    a: u8,
    b: u32,
    c: u32,
}

impl ir_image_bounds {
    pub fn new(h: (u8, u32, u32)) -> Self {
        Self {
            a: h.0,
            b: h.1,
            c: h.2,
        }
    }
}

#[repr(C)]
pub struct ir_image_strides {
    a: usize,
    b: usize,
    c: usize,
}

impl ir_image_strides {
    pub fn new(h: (usize, usize, usize)) -> Self {
        Self {
            a: h.0,
            b: h.1,
            c: h.2,
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_get_bounds(ir: *mut ir_image) -> ir_image_bounds {
    let r = unsafe { ir.as_mut().unwrap() };
    ir_image_bounds::new(match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().bounds(),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().bounds(),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().bounds()
        }
    })
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_get_extents(ir: *mut ir_image) -> ir_image_extents {
    let r = unsafe { ir.as_mut().unwrap() };
    ir_image_extents::new(match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().extents(),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().extents(),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().extents()
        }
    })
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_fits(ir: *mut ir_image, len: usize) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().fits(len),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().fits(len),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().fits(len)
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_has_aliased_samples(ir: *mut ir_image) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().has_aliased_samples(),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().has_aliased_samples(),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().has_aliased_samples()
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_in_bounds(ir: *mut ir_image, channel: u8, x: u32, y: u32) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().in_bounds(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().in_bounds(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().in_bounds(channel, x, y)
        }
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_in_bounds_index(
    ir: *mut ir_image,
    channel: u8,
    x: u32,
    y: u32,
) -> usize {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().in_bounds_index(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().in_bounds_index(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().in_bounds_index(channel, x, y)
        }
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_index(ir: *mut ir_image, channel: u8, x: u32, y: u32) -> usize {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().index(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().index(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().index(channel, x, y)
        }
    }
    .unwrap_or(usize::MAX)
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_index_ignoring_bounds(
    ir: *mut ir_image,
    channel: usize,
    x: usize,
    y: usize,
) -> usize {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().index_ignoring_bounds(channel, x, y),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => {
            r.to_real_u16().index_ignoring_bounds(channel, x, y)
        }
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().index_ignoring_bounds(channel, x, y)
        }
    }
    .unwrap_or(usize::MAX)
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_min_length(ir: *mut ir_image) -> usize {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().min_length(),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().min_length(),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().min_length()
        }
    }
    .unwrap_or(usize::MAX)
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_shrink_to(ir: *mut ir_image, channels: u8, width: u32, height: u32) {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().shrink_to(channels, width, height),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().shrink_to(channels, width, height),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().shrink_to(channels, width, height)
        }
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_strides_cwh(ir: *mut ir_image) -> ir_image_strides {
    let r = unsafe { ir.as_mut().unwrap() };
    ir_image_strides::new(match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => r.to_real_u8().strides_cwh(),
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => r.to_real_u16().strides_cwh(),
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            r.to_real_f32().strides_cwh()
        }
    })
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_as_slice(ir: *mut ir_image, slice_len: *mut usize) -> *mut c_void {
    let r = unsafe { ir.as_mut().unwrap() };

    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => {
            let mut h = r.to_real_u8();
            let a = h.as_mut_slice();
            unsafe { slice_len.write(a.len()) };
            Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
        }
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => {
            let mut h = r.to_real_u16();
            let a = h.as_mut_slice();
            unsafe { slice_len.write(a.len()) };
            Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
        }
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            let mut h = r.to_real_f32();
            let a = h.as_mut_slice();
            unsafe { slice_len.write(a.len()) };
            Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_image_slice(ir: *mut ir_image, slice_len: *mut usize) -> *mut c_void {
    let r = unsafe { ir.as_mut().unwrap() };
    match r.ty {
        ir_color_type::IR_COLOR_TYPE_NONE => todo!(),
        ir_color_type::IR_COLOR_TYPE_L8
        | ir_color_type::IR_COLOR_TYPE_LA8
        | ir_color_type::IR_COLOR_TYPE_RGB8
        | ir_color_type::IR_COLOR_TYPE_RGBA8 => match r.to_real_u8().image_mut_slice() {
            Some(a) => {
                unsafe { slice_len.write(a.len()) };
                Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
            }
            None => null_mut(),
        },
        ir_color_type::IR_COLOR_TYPE_L16
        | ir_color_type::IR_COLOR_TYPE_LA16
        | ir_color_type::IR_COLOR_TYPE_RGB16
        | ir_color_type::IR_COLOR_TYPE_RGBA16 => match r.to_real_u16().image_mut_slice() {
            Some(a) => {
                unsafe { slice_len.write(a.len()) };
                Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
            }
            None => null_mut(),
        },
        ir_color_type::IR_COLOR_TYPE_RGB32F | ir_color_type::IR_COLOR_TYPE_RGBA32F => {
            match r.to_real_f32().image_mut_slice() {
                Some(a) => {
                    unsafe { slice_len.write(a.len()) };
                    Box::leak(Box::new(a)).as_mut_ptr() as *mut c_void
                }
                None => null_mut(),
            }
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_get_sample_u8(
    ir: *mut ir_image,
    channel: u8,
    x: u32,
    y: u32,
    res: *mut u8,
) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    if let Some(a) = r.to_real_u8().get_sample(channel, x, y) {
        unsafe { res.write(*a) };
        return true;
    } else {
        return false;
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn ir_image_get_sample_u16(
    ir: *mut ir_image,
    channel: u8,
    x: u32,
    y: u32,
    res: *mut u16,
) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    if let Some(a) = r.to_real_u16().get_sample(channel, x, y) {
        unsafe { res.write(*a) };
        return true;
    } else {
        return false;
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_get_sample_f32(
    ir: *mut ir_image,
    channel: u8,
    x: u32,
    y: u32,
    res: *mut f32,
) -> bool {
    let r = unsafe { ir.as_mut().unwrap() };
    if let Some(a) = r.to_real_f32().get_sample(channel, x, y) {
        unsafe { res.write(*a) };
        return true;
    } else {
        return false;
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ir_image_resize(
    ir: *mut ir_image,
    width: u32,
    height: u32,
    filter: ir_filter_type,
) -> *mut ir_image {
    let r = unsafe { ir.as_mut().unwrap() };
    let layout = r.layout;
    let data = r.to_real_u8();
    let img = DynamicImage::ImageRgba8(
        ImageBuffer::<Rgba<u8>, Vec<u8>>::from_raw(
            layout.width,
            layout.height,
            data.as_slice().to_vec(),
        )
        .unwrap(),
    );
    let filter = match filter {
        ir_filter_type::IR_FILTER_TYPE_NEAREST => FilterType::Nearest,
        ir_filter_type::IR_FILTER_TYPE_TRIANGLE => FilterType::Triangle,
        ir_filter_type::IR_FILTER_TYPE_CATMULL_ROM => FilterType::CatmullRom,
        ir_filter_type::IR_FILTER_TYPE_GAUSSIAN => FilterType::Gaussian,
        ir_filter_type::IR_FILTER_TYPE_LANCZOS3 => FilterType::Lanczos3,
    };

    let resized = img.resize(width, height, filter);
    // println!("{:?}", resized.as_bytes());
    return image_to_ffi(Ok(resized));
}
