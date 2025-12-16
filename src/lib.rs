// Necessary redirections for Rust parts of ioilib

#![allow(unsafe_op_in_unsafe_fn)]
#![allow(static_mut_refs)] // haha weeee :3
#![feature(formatting_options)]
#![allow(dead_code)]
#![feature(c_variadic)]
#![feature(allocator_api)]

#[path = "./renderer/vulkan/mod.rs"]
mod vulkan;

#[path = "./utils/format/mod.rs"]
mod format;

#[path = "./image/mod.rs"]
mod image;

#[path = "./gamepad/mod.rs"]
mod gamepad;
