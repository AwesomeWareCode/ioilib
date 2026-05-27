#[macro_export]
macro_rules! gen_wrapper {
    ($back_type:ident, $front_type:ident, $doc:literal) => {
        #[doc = $doc]
        type $back_type = *mut ::core::ffi::c_void;
        pub struct $front_type($back_type);

        paste::paste! {
            impl Drop for $front_type {
                fn drop(&mut self) {
                    unsafe extern "C" {
                        fn [<$back_type _drop>](v: $back_type);
                    }

                    unsafe {[<$back_type _drop>](self.0)};
                }
            }
        }
    };
}
