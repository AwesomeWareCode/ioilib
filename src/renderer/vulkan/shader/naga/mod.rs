use libc::{malloc, memcpy};
use naga::back::spv;
use std::{
    ffi::{CStr, CString, c_char},
    os::raw::c_void,
};

#[unsafe(no_mangle)]
pub extern "C" fn naga_translate_source(
    source: *const c_char,
    out: *mut *mut u32,
    out_len: *mut usize,
) {
    let src = unsafe { CStr::from_ptr(source) };
    // Parse the source into a Module.
    let module: naga::Module = naga::front::wgsl::parse_str(&src.to_string_lossy()).unwrap();

    // Validate the module.
    // Validation can be made less restrictive by changing the ValidationFlags.
    let module_info: naga::valid::ModuleInfo = naga::valid::Validator::new(
        naga::valid::ValidationFlags::all(),
        naga::valid::Capabilities::all(),
    )
    .subgroup_stages(naga::valid::ShaderStages::all())
    .subgroup_operations(naga::valid::SubgroupOperationSet::all())
    .validate(&module)
    .unwrap();

    let mut v = Box::leak(Box::new(vec![]));
    spv::Writer::new(&spv::Options {
        ..Default::default()
    })
    .unwrap()
    .write(&module, &module_info, None, &None, &mut v);
    unsafe {
        *out_len = v.len();

        let o = malloc(v.len());

        memcpy(o, v.as_ptr() as *const c_void, v.len());

        *out = o as *mut u32;
    }
}
