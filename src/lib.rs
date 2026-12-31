// Necessary redirections for Rust parts of ioilib

#![allow(unsafe_op_in_unsafe_fn)]
#![allow(static_mut_refs)] // haha weeee :3
#![allow(dead_code)]
#![feature(formatting_options)]

use std::ffi::{CString, c_char, c_void};

// #[cfg(not(target_arch = "wasm32"))]
// #[path = "./renderer/vulkan/mod.rs"]
// mod vulkan;

#[cfg(target_os = "linux")]
#[cfg(feature = "drm")]
#[path = "./platform/linux/window/drm/drm.rs"]
mod drm;

#[path = "./utils/format/mod.rs"]
mod format;

#[path = "./image/mod.rs"]
pub mod image;

/* gilrs is supposed to support wasm, however due to the way we build it will not work. */
#[cfg(not(target_family = "wasm"))]
#[cfg(feature = "gamepad")]
#[path = "./gamepad/mod.rs"]
mod gamepad;

#[path = "./text/mod.rs"]
mod text;

#[cfg(feature = "wgpu")]
#[path = "./renderer/wgpu/mod.rs"]
mod wgpu_mod;

#[unsafe(no_mangle)]
pub extern "C" fn ioilib_rust_type_free(ty: *mut c_void) {
    let _ = unsafe { Box::from_raw(ty.as_mut().unwrap()) };
}

/// Install a panic hook to have Rust's panic mimic what you get with ioilib's panic.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn il_rust_install_panic(func: unsafe extern "C" fn(c: *const c_char)) {
    std::panic::set_hook(Box::new(move |info| {
        let st = Box::leak(Box::new(CString::new(info.to_string()).unwrap()));
        func(st.as_ptr());
    }));
}
