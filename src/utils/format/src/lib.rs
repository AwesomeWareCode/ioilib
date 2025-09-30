// #![no_std]
#![allow(unsafe_op_in_unsafe_fn)]
#![allow(static_mut_refs)] // haha weeee :3
#![feature(formatting_options)]
#![allow(dead_code)]
#![feature(c_variadic)]
#![feature(allocator_api)]

extern crate alloc;

use alloc::{
    boxed::Box,
    ffi::CString,
    format,
    string::{String, ToString},
    vec::Vec,
};
use core::{
    ffi::{CStr, c_char},
    fmt::{Debug, Display, FormattingOptions},
    slice,
};
use regex::Regex;
use widestring::U16CStr;

#[repr(C)]
#[derive(Debug, Clone)]
enum PrintType {
    Bool = 0,
    Int8,
    Int16,
    Int32,
    Uint8,
    Uint16,
    Uint32,
    Char,
    CharArray,
    Int64,
    Uint64,
    ConstCharArray,
    Float,
    Double,
    WCharArray,
    ConstWCharArray,
}

#[repr(C)]
#[derive(Clone, Copy)]
union PrintVal {
    a: bool,
    b: i8,
    c: i16,
    d: i32,
    e: u8,
    f: u16,
    g: u32,
    h: c_char,
    i: *mut c_char,
    j: i64,
    k: u64,
    l: *mut c_char,
    m: f32,
    n: f64,
    o: *mut u16,
    p: *mut u16,
}

#[repr(C)]
#[derive(Clone)]
struct PrintArg {
    ty: PrintType,
    val: PrintVal,
}

struct Formatter {
    values: Vec<PrintArg>,
}

#[unsafe(no_mangle)]
extern "C" fn __formatter_new() -> *mut Formatter {
    let formatter = Formatter { values: Vec::new() };
    return Box::leak(Box::new(formatter));
}

#[unsafe(no_mangle)]
extern "C" fn __formatter_push(fmt: *mut Formatter, val: PrintArg) {
    unsafe { fmt.as_mut().unwrap().values.push(val) };
}

#[unsafe(no_mangle)]
extern "C" fn __formatter_go_u(
    fmtter: *mut Formatter,
    fmt: *const u8,
    strlen: usize,
    out: *mut u8,
    outlen: usize,
) {
    let arr = unsafe { slice::from_raw_parts(fmt, strlen) };

    let fmt = String::from_utf8_lossy(arr).to_string();

    let mut st = formatter_go_gen(fmtter, fmt);

    let mut bytes = unsafe { st.as_bytes_mut() };
    if bytes.len() > outlen {
        bytes = &mut bytes[..outlen];
    }

    unsafe { core::ptr::copy_nonoverlapping(bytes.as_ptr(), out, bytes.len()) };
}

#[unsafe(no_mangle)]
extern "C" fn __formatter_go_w(
    fmtter: *mut Formatter,
    fmt: *const u16,
    strlen: usize,
    out: *mut u16,
    outlen: usize,
) {
    let arr = unsafe { slice::from_raw_parts(fmt, strlen) };

    let fmt = String::from_utf16_lossy(arr);

    let mut bytes = str::encode_utf16(&formatter_go_gen(fmtter, fmt)).collect::<Vec<_>>();

    if bytes.len() > outlen {
        bytes = bytes[..outlen].to_vec();
    }

    unsafe { core::ptr::copy_nonoverlapping(bytes.as_ptr(), out, bytes.len()) };
}

#[unsafe(no_mangle)]
extern "C" fn __formatter_free(fmtter: *mut Formatter) {
    let _ = unsafe { Box::from_raw(fmtter.as_mut().unwrap()) };
}

fn formatter_go_gen(fmtter: *mut Formatter, fmt: String) -> String {
    let re = Regex::new("\\{(.*?)\\}").unwrap();

    let values = unsafe { fmtter.as_mut().unwrap() }.values.clone();

    let mut last_end = 0;
    let mut arr_pos = 0;
    let mut args = String::new();

    re.find_iter(&fmt).for_each(|f| {
        let start = f.start();
        let sec = &fmt[last_end..start];

        last_end = start + f.end() - f.start();
        args += sec;

        if let Some(v) = values.get(arr_pos) {
            let f = &mut alloc::fmt::Formatter::new(&mut args, FormattingOptions::new());

            let val = v.val;
            match v.ty {
                PrintType::Bool => {
                    <bool as Display>::fmt(unsafe { &val.a }, f).unwrap();
                }
                PrintType::Int8 => {
                    <i8 as Display>::fmt(unsafe { &val.b }, f).unwrap();
                }
                PrintType::Int16 => {
                    <i16 as Display>::fmt(unsafe { &val.c }, f).unwrap();
                }
                PrintType::Int32 => {
                    <i32 as Display>::fmt(unsafe { &val.d }, f).unwrap();
                }
                PrintType::Uint8 => {
                    <u8 as Display>::fmt(unsafe { &val.e }, f).unwrap();
                }
                PrintType::Uint16 => {
                    <u16 as Display>::fmt(unsafe { &val.f }, f).unwrap();
                }
                PrintType::Uint32 => {
                    <u32 as Display>::fmt(unsafe { &val.g }, f).unwrap();
                }
                PrintType::Char => {
                    <c_char as Display>::fmt(unsafe { &val.h }, f).unwrap();
                }
                PrintType::CharArray => {
                    let st_raw = unsafe { CStr::from_ptr(val.i) };
                    let h = st_raw.to_str().unwrap().to_string();
                    <String as Display>::fmt(&h, f).unwrap();
                }
                PrintType::Int64 => {
                    <i64 as Display>::fmt(unsafe { &val.j }, f).unwrap();
                }
                PrintType::Uint64 => {
                    <u64 as Display>::fmt(unsafe { &val.k }, f).unwrap();
                }
                PrintType::ConstCharArray => {
                    let st_raw = unsafe { CString::from_raw(val.l) };
                    let h = st_raw.to_str().unwrap().to_string();
                    <String as Display>::fmt(&h, f).unwrap();
                }
                PrintType::Float => {
                    <f32 as Display>::fmt(unsafe { &val.m }, f).unwrap();
                }
                PrintType::Double => {
                    <f64 as Display>::fmt(unsafe { &val.n }, f).unwrap();
                }
                PrintType::WCharArray => {
                    let st_raw = unsafe { U16CStr::from_ptr_str(val.o) };
                    let h = st_raw.to_string().unwrap();
                    <String as Display>::fmt(&h, f).unwrap();
                }
                PrintType::ConstWCharArray => {
                    let st_raw = unsafe { U16CStr::from_ptr_str(val.p) };
                    let h = st_raw.to_string().unwrap();
                    <String as Display>::fmt(&h, f).unwrap();
                }
            }
        }

        arr_pos += 1;
    });

    args += &fmt[last_end..];

    return format!("{}", args);
}

// unsafe extern "C" {
//     fn printf(format: *const c_char, ...) -> c_int;
//     fn exit(_: c_int);
// }

// #[panic_handler]
// fn panic(info: &PanicInfo) -> ! {
//     let st = format!("{}", info);
//     let cst = CString::new(st).unwrap();
//     let fmt = CString::new("%s").unwrap();
//     unsafe {
//         printf(fmt.as_ptr(), cst.as_ptr());
//         exit(1);
//     }
//     loop {}
// }

// static mut ARENA: [u8; 10000] = [0; 10000];

// #[global_allocator]
// static ALLOCATOR: Talck<spin::Mutex<()>, ClaimOnOom> = Talc::new(unsafe {
//     // if we're in a hosted environment, the Rust runtime may allocate before
//     // main() is called, so we need to initialize the arena automatically
//     ClaimOnOom::new(Span::from_array(core::ptr::addr_of!(ARENA).cast_mut()))
// })
// .lock();
