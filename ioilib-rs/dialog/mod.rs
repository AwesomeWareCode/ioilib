use std::{ffi::CString, os::raw::c_char, str::FromStr};

use crate::gen_wrapper;

gen_wrapper!(
    il_dialog,
    Dialog,
    "A message box meant for displaying a singular message.

This opts to create a native message box, calling as little of our own code
as possible, because this is used in the panic function and when handling
crashes. On Linux, that means loading in Qt/GTK at runtime based on whatever
the user has installed, since it doesn't have a real native UI."
);

impl Dialog {
    pub fn new() -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_dialog_construct() -> il_dialog;
        }
        Self(unsafe { il_dialog_construct() })
    }
    pub fn show(&self, str: String) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_dialog_show(d: il_dialog, str: *const c_char);
        }
        let str = CString::from_str(&str).unwrap();
        unsafe {
            il_dialog_show(self.0, str.as_ptr());
        }
    }
}
