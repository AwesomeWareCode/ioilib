// Necessary redirections for Rust parts of ioilib

#![allow(unsafe_op_in_unsafe_fn)]
#![allow(static_mut_refs)] // haha weeee :3
#![feature(formatting_options)]
#![allow(dead_code)]
#![feature(c_variadic)]
#![feature(allocator_api)]

use std::ffi::c_void;

#[cfg(not(all(target_family = "wasm", target_os = "unknown")))]
#[path = "./renderer/vulkan/mod.rs"]
mod vulkan;

#[cfg(target_os = "linux")]
#[path = "./platform/linux/window/drm/drm.rs"]
mod drm;

#[path = "./utils/format/mod.rs"]
mod format;

#[path = "./image/mod.rs"]
mod image;

#[path = "./gamepad/mod.rs"]
mod gamepad;

#[path = "./text/mod.rs"]
mod text;

#[unsafe(no_mangle)]
pub extern "C" fn ioilib_rust_type_free(ty: *mut c_void) {
    let _ = unsafe { Box::from_raw(ty.as_mut().unwrap()) };
}
