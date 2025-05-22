#![no_std]
#![allow(unsafe_op_in_unsafe_fn)]
#![allow(static_mut_refs)] // haha weeee :3
#![feature(formatting_options)]
#![feature(inherent_str_constructors)]

extern crate alloc;

use alloc::{
    ffi::CString,
    format,
    string::{String, ToString},
    vec::{self, Vec},
};
use core::{
    arch::asm,
    cell::LazyCell,
    ffi::{CStr, c_char},
    fmt::{Debug, Display, Formatter, FormattingOptions},
    ptr::write,
    slice,
};
use regex::Regex;
use spin::Mutex;
use syscalls::syscall;
use widestring::U16CStr;

#[repr(C)]
#[derive(Debug)]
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
struct PrintArg {
    ty: PrintType,
    val: PrintVal,
}

static mut VALUES: LazyCell<Mutex<Vec<PrintArg>>> = LazyCell::new(|| Mutex::new(alloc::vec![]));

#[unsafe(no_mangle)]
extern "C" fn __printer_clear() {
    unsafe { VALUES.lock().truncate(0) };
}

#[unsafe(no_mangle)]
extern "C" fn __printer_push(val: PrintArg) {
    unsafe { VALUES.lock().push(val) };
}

fn printer_go_gen(fmt: String) {
    let re = Regex::new("\\{(.*?)\\}").unwrap();

    let values = unsafe { VALUES.lock() };
    let mut last_end = 0;
    let mut arr_pos = 0;
    let mut args = String::new();

    re.find_iter(&fmt).for_each(|f| {
        let start = f.start();
        let sec = &fmt[last_end..start];

        last_end = start + f.end() - f.start();
        args += sec;

        let v = values.get(arr_pos).unwrap();

        let f = &mut Formatter::new(&mut args, FormattingOptions::new());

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

        arr_pos += 1;
    });

    args += &fmt[last_end..];

    let fin = format!("{}", args);
    let fin = fin.as_str();

    // Since we're choosing not to link against Rust's standard library, we have to print manually.
    #[cfg(target_os = "linux")]
    unsafe {
        syscall!(syscalls::Sysno::write, 1, fin.as_ptr(), fin.len()).unwrap();
    }
}

#[unsafe(no_mangle)]
extern "C" fn __printer_go_u(fmt: *const u8, strlen: usize) {
    let arr = unsafe { slice::from_raw_parts(fmt, strlen) };

    let fmt = String::from_utf8_lossy(arr).to_string();

    printer_go_gen(fmt);
}

#[unsafe(no_mangle)]
extern "C" fn __printer_go_w(fmt: *const u16, strlen: usize) {
    let arr = unsafe { slice::from_raw_parts(fmt, strlen) };

    let fmt = String::from_utf16_lossy(arr);

    printer_go_gen(fmt);
}
