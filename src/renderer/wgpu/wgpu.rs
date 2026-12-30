use std::ptr::{null, null_mut};

use crate::image::ir_image;

struct Renderer {
    cur_shader: Option<Shader>,
}

struct Texture {}

struct Shader {}

struct ShaderBuilder {}

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TextureFilter {
    Point,
    Linear,
}

#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TextureWrap {
    Repeat = 0,
    Clamp,
    MirrorRepeat,
    MirrorClamp,
}

#[repr(u8)]
#[allow(non_camel_case_types)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum TextureFormat {
    Undefined = 0,
    R8G8B8A8_SINT,
    R8G8B8A8_UINT,
    R8G8B8A8_UNORM,
    R8G8B8A8_SNORM,
    A8B8G8R8_UNORM_PACK32,
    A8B8G8R8_SNORM_PACK32,
    A8B8G8R8_SINT_PACK32,
    A8B8G8R8_UINT_PACK32,
    R16G16B16A16_SFLOAT,
    R16G16B16A16_SINT,
    R16G16B16A16_UINT,
    R32_SFLOAT,
    R32_SINT,
    R32_UINT,
    R32G32_SFLOAT,
    R32G32_SINT,
    R32G32_UINT,
    R32G32B32A32_SFLOAT,
    R32G32B32A32_SINT,
    R32G32B32A32_UINT,
    R8G8B8A8_SRGB,
}

#[repr(C)]
struct TextureOptions {}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct WGPUTexturePFN {
    pub destroy: Option<unsafe extern "C" fn(this: *mut Texture)>,
    pub width: Option<unsafe extern "C" fn(this: *mut Texture) -> i32>,
    pub height: Option<unsafe extern "C" fn(this: *mut Texture) -> i32>,
    pub set_filter: Option<unsafe extern "C" fn(this: *mut Texture, filter: TextureFilter)>,
    pub set_wrap: Option<unsafe extern "C" fn(this: *mut Texture, wrap: TextureWrap)>,
    pub set_shader: Option<unsafe extern "C" fn(this: *mut Texture, shader: *mut Shader)>,
    pub copy_texture: Option<
        unsafe extern "C" fn(
            this: *mut Texture,
            dst: *mut Texture,
            source_x: f32,
            source_y: f32,
            dest_x: f32,
            dest_y: f32,
        ),
    >,
    pub to_image: Option<unsafe extern "C" fn(this: *mut Texture) -> *mut ir_image>,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct WGPURendererPFN {
    pub begin_rendering: Option<unsafe extern "C" fn(this: *mut Renderer)>,
    pub end_rendering: Option<unsafe extern "C" fn(this: *mut Renderer)>,
    pub begin_texture_render:
        Option<unsafe extern "C" fn(this: *mut Renderer, target: *mut Texture)>,
    pub end_texture_render: Option<unsafe extern "C" fn(this: *mut Renderer)>,
    pub set_shader: Option<unsafe extern "C" fn(this: *mut Renderer, shader: *mut Shader)>,
    pub reset_shader: Option<unsafe extern "C" fn(this: *mut Renderer)>,
    pub clear_background:
        Option<unsafe extern "C" fn(this: *mut Renderer, r: f32, g: f32, b: f32, a: f32)>,
    pub fps: Option<unsafe extern "C" fn(this: *mut Renderer) -> i64>,
    pub set_target_fps: Option<unsafe extern "C" fn(this: *mut Renderer, fps: i64)>,
    pub load_texture_from_image:
        Option<unsafe extern "C" fn(this: *mut Renderer, image: *mut ir_image) -> *mut Texture>,
    pub load_texture_blank_ex: Option<
        unsafe extern "C" fn(
            this: *mut Renderer,
            width: u32,
            height: u32,
            length: u32,
            format: TextureFormat,
        ) -> *mut Texture,
    >,
    pub update_texture: Option<
        unsafe extern "C" fn(
            this: *mut Renderer,
            texture: *mut Texture,
            data: *mut u8,
            size: usize,
        ),
    >,
    pub draw_texture_opt:
        Option<unsafe extern "C" fn(this: *mut Renderer, options: TextureOptions)>,
    pub shader_from_builder: Option<
        unsafe extern "C" fn(this: *mut Renderer, builder: *mut ShaderBuilder) -> *mut Shader,
    >,
    pub gpu_num: Option<unsafe extern "C" fn(this: *mut Renderer) -> usize>,
    pub screenshot: Option<unsafe extern "C" fn(this: *mut Renderer, callback: fn(*mut ir_image))>,
}

impl Renderer {
    pub unsafe extern "C" fn begin_rendering(this: *mut Self) {
        // unimplemented!("begin_rendering")
    }

    pub unsafe extern "C" fn end_rendering(this: *mut Self) {
        // unimplemented!("end_rendering")
    }

    pub unsafe extern "C" fn begin_texture_render(this: *mut Self, target: *mut Texture) {
        // unimplemented!("begin_texture_render")
    }

    pub unsafe extern "C" fn end_texture_render(this: *mut Self) {
        // unimplemented!("end_texture_render")
    }

    pub unsafe extern "C" fn set_shader(this: *mut Self, shader: *mut Shader) {
        if shader.is_null() {
            (*this).cur_shader = None;
        } else {
            // (*this).cur_shader = Some(shader.as_mut().unwrap());
        }
    }

    pub unsafe extern "C" fn reset_shader(this: *mut Self) {
        (*this).cur_shader = None;
    }

    pub unsafe extern "C" fn clear_background(this: *mut Self, r: f32, g: f32, b: f32, a: f32) {
        // unimplemented!("clear_background")
    }

    pub unsafe extern "C" fn fps(this: *mut Self) -> i64 {
        // unimplemented!("fps")
        0
    }

    pub unsafe extern "C" fn set_target_fps(this: *mut Self, fps: i64) {
        // unimplemented!("set_target_fps")
    }

    pub unsafe extern "C" fn load_texture_from_image(
        this: *mut Self,
        image: *mut ir_image,
    ) -> *mut Texture {
        // unimplemented!("load_texture_from_image")
        Box::leak(Box::new(Texture {}))
    }

    pub unsafe extern "C" fn load_texture_blank_ex(
        this: *mut Self,
        width: u32,
        height: u32,
        length: u32,
        format: TextureFormat,
    ) -> *mut Texture {
        // unimplemented!("load_texture_blank_ex")
        Box::leak(Box::new(Texture {}))
    }

    pub unsafe extern "C" fn update_texture(
        this: *mut Self,
        texture: *mut Texture,
        data: *mut u8,
        size: usize,
    ) {
        // unimplemented!("update_texture")
    }

    pub unsafe extern "C" fn draw_texture_opt(this: *mut Self, options: TextureOptions) {
        // unimplemented!("draw_texture_opt")
    }

    pub unsafe extern "C" fn shader_from_builder(
        this: *mut Self,
        builder: *mut ShaderBuilder,
    ) -> *mut Shader {
        Box::leak(Box::new(Shader {}))
    }

    pub unsafe extern "C" fn gpu_num(_this: *mut Self) -> usize {
        /* does wgpu even let us use multiple gpus? lmao */
        1
    }

    pub unsafe extern "C" fn screenshot(this: *mut Self, callback: fn(*mut ir_image)) {
        // unimplemented!("screenshot")
    }
}

impl Texture {
    pub unsafe extern "C" fn destroy(this: *mut Self) {
        drop(Box::from_raw(this));
    }

    pub unsafe extern "C" fn width(this: *mut Self) -> i32 {
        // unimplemented!("width")
        0
    }

    pub unsafe extern "C" fn height(this: *mut Self) -> i32 {
        // unimplemented!("height")
        0
    }

    pub unsafe extern "C" fn set_filter(this: *mut Self, filter: TextureFilter) {
        // unimplemented!("set_filter")
    }

    pub unsafe extern "C" fn set_wrap(this: *mut Self, wrap: TextureWrap) {
        // unimplemented!("set_wrap")
    }

    pub unsafe extern "C" fn set_shader(this: *mut Self, shader: *mut Shader) {
        // unimplemented!("set_shader")
    }

    pub unsafe extern "C" fn copy_texture(
        this: *mut Self,
        dst: *mut Texture,
        source_x: f32,
        source_y: f32,
        dest_x: f32,
        dest_y: f32,
    ) {
        // unimplemented!("copy_texture")
    }

    pub unsafe extern "C" fn to_image(this: *mut Self) -> *mut ir_image {
        // unimplemented!("to_image")
        null_mut()
    }
}

#[unsafe(no_mangle)]
unsafe extern "C" fn il_wgpu_populate(pfn: *mut WGPURendererPFN) {
    (*pfn).begin_rendering = Some(Renderer::begin_rendering);
    (*pfn).end_rendering = Some(Renderer::end_rendering);
    (*pfn).begin_texture_render = Some(Renderer::begin_texture_render);
    (*pfn).end_texture_render = Some(Renderer::end_texture_render);
    (*pfn).set_shader = Some(Renderer::set_shader);
    (*pfn).reset_shader = Some(Renderer::reset_shader);
    (*pfn).clear_background = Some(Renderer::clear_background);
    (*pfn).fps = Some(Renderer::fps);
    (*pfn).set_target_fps = Some(Renderer::set_target_fps);
    (*pfn).load_texture_from_image = Some(Renderer::load_texture_from_image);
    (*pfn).load_texture_blank_ex = Some(Renderer::load_texture_blank_ex);
    (*pfn).update_texture = Some(Renderer::update_texture);
    (*pfn).draw_texture_opt = Some(Renderer::draw_texture_opt);
    (*pfn).shader_from_builder = Some(Renderer::shader_from_builder);
    (*pfn).gpu_num = Some(Renderer::gpu_num);
    (*pfn).screenshot = Some(Renderer::screenshot);
}

#[unsafe(no_mangle)]
unsafe extern "C" fn il_wgpu_texture_populate(pfn: *mut WGPUTexturePFN) {
    (*pfn).destroy = Some(Texture::destroy);
    (*pfn).width = Some(Texture::width);
    (*pfn).height = Some(Texture::height);
    (*pfn).set_filter = Some(Texture::set_filter);
    (*pfn).set_wrap = Some(Texture::set_wrap);
    (*pfn).set_shader = Some(Texture::set_shader);
    (*pfn).copy_texture = Some(Texture::copy_texture);
    (*pfn).to_image = Some(Texture::to_image);
}
