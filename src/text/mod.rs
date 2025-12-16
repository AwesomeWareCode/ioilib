#![allow(non_camel_case_types)]

use std::{ffi::CString, os::raw::c_char, ptr::null};

use fontdue::{FontSettings, LineMetrics, layout::GlyphRasterConfig};
use libc::wchar_t;

#[repr(C)]
pub struct font_settings_t {
    pub collection_index: u32,
    pub scale: f32,
    pub load_substitutions: bool,
}

#[unsafe(no_mangle)]
pub extern "C" fn font_settings_default() -> font_settings_t {
    let v = FontSettings::default();
    return font_settings_t {
        collection_index: v.collection_index,
        scale: v.scale,
        load_substitutions: v.load_substitutions,
    };
}

#[repr(C)]
pub struct line_metrics_t {
    pub ascent: f32,
    pub descent: f32,
    pub line_gap: f32,
    pub new_line_size: f32,
}

#[repr(C)]
pub struct metrics_t {
    pub xmin: i32,
    pub ymin: i32,
    pub width: usize,
    pub height: usize,
    pub advance_width: f32,
    pub advance_height: f32,
    pub bounds: outline_bounds_t,
}

#[repr(C)]
pub struct outline_bounds_t {
    pub xmin: f32,
    pub ymin: f32,
    pub width: f32,
    pub height: f32,
}

#[repr(C)]
pub struct glyph_raster_config_t {
    pub glyph_index: u16,
    pub px: f32,
    pub font_hash: usize,
}

pub struct fontdue_font_t {
    font: ::fontdue::Font,
}

// #[unsafe(no_mangle)]
// pub extern "C" fn fd_chars(f: *const fontdue_font) {}

#[unsafe(no_mangle)]
pub extern "C" fn fd_from_bytes(
    data: *const u8,
    len: usize,
    settings: font_settings_t,
    out: *mut *mut fontdue_font_t,
) -> *const c_char {
    let data = unsafe { std::slice::from_raw_parts(data, len) };
    let settings = FontSettings {
        collection_index: settings.collection_index,
        scale: settings.scale,
        load_substitutions: settings.load_substitutions,
    };

    match fontdue::Font::from_bytes(data, settings) {
        Ok(font) => {
            unsafe { *out = Box::leak(Box::new(fontdue_font_t { font })) as *mut fontdue_font_t }
            return null();
        }
        Err(err) => return Box::leak(Box::new(CString::new(err).unwrap())).as_ptr(),
    };
}

#[unsafe(no_mangle)]
pub extern "C" fn fd_file_hash(f: *const fontdue_font_t) -> usize {
    unsafe { f.as_ref().unwrap_unchecked() }.font.file_hash()
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_glyph_count(f: *const fontdue_font_t) -> u16 {
    unsafe { f.as_ref().unwrap_unchecked() }.font.glyph_count()
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_has_glyph(f: *const fontdue_font_t, character: wchar_t) -> bool {
    unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .has_glyph(char::from_u32(character as u32).unwrap())
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_horizontal_kern(
    f: *const fontdue_font_t,
    left: wchar_t,
    right: wchar_t,
    px: f32,
    out: *mut f32,
) -> bool {
    match unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .horizontal_kern(
            char::from_u32(left as u32).unwrap(),
            char::from_u32(right as u32).unwrap(),
            px,
        ) {
        Some(h) => {
            unsafe { *out = h };
            true
        }
        None => false,
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_horizontal_kern_indexed(
    f: *const fontdue_font_t,
    left: u16,
    right: u16,
    px: f32,
    out: *mut f32,
) -> bool {
    match unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .horizontal_kern_indexed(left, right, px)
    {
        Some(h) => {
            unsafe { *out = h };
            true
        }
        None => false,
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_horizontal_line_metrics(
    f: *const fontdue_font_t,
    px: f32,
    out: *mut line_metrics_t,
) -> bool {
    match unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .horizontal_line_metrics(px)
    {
        Some(h) => {
            unsafe {
                (*out).ascent = h.ascent;
                (*out).descent = h.descent;
                (*out).line_gap = h.line_gap;
                (*out).new_line_size = h.new_line_size;
            }
            true
        }
        None => false,
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_lookup_glyph_index(f: *const fontdue_font_t, character: wchar_t) -> u16 {
    unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .lookup_glyph_index(char::from_u32(character as u32).unwrap())
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_metrics(f: *const fontdue_font_t, character: wchar_t, px: f32) -> metrics_t {
    let metrics = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .metrics(char::from_u32(character as u32).unwrap(), px);

    metrics_t {
        xmin: metrics.xmin,
        ymin: metrics.ymin,
        width: metrics.width,
        height: metrics.height,
        advance_width: metrics.advance_width,
        advance_height: metrics.advance_height,
        bounds: outline_bounds_t {
            xmin: metrics.bounds.xmin,
            ymin: metrics.bounds.ymin,
            width: metrics.bounds.width,
            height: metrics.bounds.height,
        },
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_metrics_indexed(f: *const fontdue_font_t, index: u16, px: f32) -> metrics_t {
    let metrics = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .metrics_indexed(index, px);

    metrics_t {
        xmin: metrics.xmin,
        ymin: metrics.ymin,
        width: metrics.width,
        height: metrics.height,
        advance_width: metrics.advance_width,
        advance_height: metrics.advance_height,
        bounds: outline_bounds_t {
            xmin: metrics.bounds.xmin,
            ymin: metrics.bounds.ymin,
            width: metrics.bounds.width,
            height: metrics.bounds.height,
        },
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_name(f: *const fontdue_font_t) -> *const c_char {
    match unsafe { f.as_ref().unwrap_unchecked() }.font.name() {
        Some(ch) => Box::leak(Box::new(CString::new(ch).unwrap())).as_ptr(),
        None => todo!(),
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize(
    f: *const fontdue_font_t,
    character: wchar_t,
    px: f32,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize(char::from_u32(character as u32).unwrap(), px);
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize_config(
    f: *const fontdue_font_t,
    cfg: glyph_raster_config_t,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize_config(GlyphRasterConfig {
            glyph_index: cfg.glyph_index,
            px: cfg.px,
            font_hash: cfg.font_hash,
        });
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize_config_subpixel(
    f: *const fontdue_font_t,
    cfg: glyph_raster_config_t,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize_config_subpixel(GlyphRasterConfig {
            glyph_index: cfg.glyph_index,
            px: cfg.px,
            font_hash: cfg.font_hash,
        });
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize_indexed(
    f: *const fontdue_font_t,
    index: u16,
    px: f32,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize_indexed(index, px);
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize_indexed_subpixel(
    f: *const fontdue_font_t,
    index: u16,
    px: f32,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize_indexed_subpixel(index, px);
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_rasterize_subpixel(
    f: *const fontdue_font_t,
    character: wchar_t,
    px: f32,
    metrics: *mut metrics_t,
    out_data: *mut *mut u8,
    out_size: *mut usize,
) {
    let (m, r) = unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .rasterize_subpixel(char::from_u32(character as u32).unwrap(), px);
    unsafe {
        *metrics = metrics_t {
            xmin: m.xmin,
            ymin: m.ymin,
            width: m.width,
            height: m.height,
            advance_width: m.advance_width,
            advance_height: m.advance_height,
            bounds: outline_bounds_t {
                xmin: m.bounds.xmin,
                ymin: m.bounds.ymin,
                width: m.bounds.width,
                height: m.bounds.height,
            },
        }
    };
    let r = Box::leak(Box::new(r));
    unsafe {
        *out_data = r.as_mut_ptr();
        *out_size = r.len();
    };
}

#[unsafe(no_mangle)]
pub extern "C" fn fd_scale_factor(f: *const fontdue_font_t, px: f32) -> f32 {
    unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .scale_factor(px)
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_units_per_em(f: *const fontdue_font_t) -> f32 {
    unsafe { f.as_ref().unwrap_unchecked() }.font.units_per_em()
}
#[unsafe(no_mangle)]
pub extern "C" fn fd_vertical_line_metrics(
    f: *const fontdue_font_t,
    px: f32,
    out: *mut line_metrics_t,
) -> bool {
    match unsafe { f.as_ref().unwrap_unchecked() }
        .font
        .vertical_line_metrics(px)
    {
        Some(h) => {
            unsafe {
                (*out).ascent = h.ascent;
                (*out).descent = h.descent;
                (*out).line_gap = h.line_gap;
                (*out).new_line_size = h.new_line_size;
            }
            true
        }
        None => false,
    }
}
