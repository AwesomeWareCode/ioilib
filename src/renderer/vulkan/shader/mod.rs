use shaderc::{self};
use std::{
    ffi::CStr,
    os::raw::{c_char, c_void},
};

#[repr(C)]
struct CompiledSPIRV {
    data: *const u32,
    len: usize,
}

fn shader_compile(
    source_text: &str,
    shader_kind: shaderc::ShaderKind,
    input_file_name: &str,
) -> Vec<u32> {
    let compiler = shaderc::Compiler::new().unwrap();
    let mut options = shaderc::CompileOptions::new().unwrap();
    options.set_optimization_level(shaderc::OptimizationLevel::Performance);
    options.set_target_env(
        shaderc::TargetEnv::Vulkan,
        shaderc::EnvVersion::Vulkan1_1 as u32,
    );
    let binary_result = compiler
        .compile_into_spirv(
            source_text,
            shader_kind,
            input_file_name,
            "main",
            Some(&options),
        )
        .unwrap();

    binary_result.as_binary().to_vec()
}

#[unsafe(no_mangle)]
extern "C" fn with_compiled_spirv(
    vert: *const c_char,
    frag: *const c_char,
    userdata: *mut c_void,
    f: extern "C" fn(vert: CompiledSPIRV, frag: CompiledSPIRV, ud: *mut c_void),
) {
    assert!(!vert.is_null());
    assert!(vert.is_aligned());
    assert!(!frag.is_null());
    assert!(frag.is_aligned());

    let vert = unsafe { CStr::from_ptr(vert) }
        .to_string_lossy()
        .to_string();
    let frag = unsafe { CStr::from_ptr(frag) }
        .to_string_lossy()
        .to_string();

    let vbuf = shader_compile(&vert, shaderc::ShaderKind::Vertex, "vertex");
    let fbuf = shader_compile(&frag, shaderc::ShaderKind::Fragment, "fragment");
    let vs = CompiledSPIRV {
        data: vbuf.as_ptr(),
        len: vbuf.len(),
    };
    let fs = CompiledSPIRV {
        data: fbuf.as_ptr(),
        len: fbuf.len(),
    };
    f(vs, fs, userdata);
}
