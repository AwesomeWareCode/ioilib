use std::process::exit;

use crate::dialog::Dialog;

pub mod audio;
pub mod dialog;
pub mod gamepad;
pub mod renderer;
pub mod shader;
pub mod types;
pub mod window;

mod helper;

/// Install a panic hook to have Rust's panic mimic what you get with ioilib's panic.
pub fn install_ioilib_panic() {
    std::panic::set_hook(Box::new(|info| {
        let dialog = Dialog::new();
        dialog.show(info.to_string());

        /* Rust doesn't have an alternative to raise(SIGTRAP), so we null pointer deref so that we can get a backtrace with gdb. */
        let func: *const extern "C" fn() = std::ptr::null();
        (unsafe { *func })();
    }));
}
