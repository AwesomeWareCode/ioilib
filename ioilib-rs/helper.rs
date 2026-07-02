#[macro_export]
macro_rules! gen_wrapper {
    ($back_type:ident, $front_type:ident, $doc:literal) => {
        #[doc = $doc]
        #[derive(Clone, Copy)]
        #[repr(C)]
        pub struct $back_type([u8; size_of::<*mut ::core::ffi::c_void>()]);
        pub struct $front_type(pub(super) $back_type);

        impl $back_type {
            #[doc = "Return null pointer for type."]
            #[doc = "SAFETY: Make sure this is initialized!"]
            #[allow(dead_code)]
            pub(super) unsafe fn null() -> Self {
                return Self([0; size_of::<*mut ::core::ffi::c_void>()]);
            }
            #[allow(dead_code)]
            pub(super) fn is_null(&self) -> bool {
                return self.0 == [0; size_of::<*mut ::core::ffi::c_void>()];
            }
        }

        paste::paste! {
            impl Drop for $front_type {
                fn drop(&mut self) {
                    #[link(name = "ioilib")]
                    unsafe extern "C" {
                        fn [<$back_type _drop>](v: $back_type);
                    }

                    unsafe {[<$back_type _drop>](self.0)};
                }
            }
        }
    };
}
