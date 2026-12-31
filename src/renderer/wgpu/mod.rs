use std::{
    marker::{PhantomData, PhantomPinned},
    ptr::null_mut,
    sync::{Arc, Mutex},
};

use image::EncodableLayout;
use wgpu::{
    ShaderModule, TextureView,
    rwh::{RawDisplayHandle, RawWindowHandle, WebDisplayHandle, WebWindowHandle},
};

use crate::{image::ir_image, text};

struct Frame {
    surface_texture: wgpu::SurfaceTexture,
    encoder: wgpu::CommandEncoder,
    view: TextureView,
}

struct Renderer {
    surface: wgpu::Surface<'static>,
    device: wgpu::Device,
    queue: wgpu::Queue,
    config: wgpu::SurfaceConfiguration,
    frame: Option<Frame>,
    cur_shader: Option<Shader>,
}

struct Texture {
    texture: wgpu::Texture,
    view: wgpu::TextureView,
}

struct Shader {
    vert: wgpu::ShaderModule,
    frag: wgpu::ShaderModule,
}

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

impl TextureFormat {
    /// Returns the equivalent wgpu format, or `None` for `Undefined`.
    pub const fn to_wgpu(self) -> Option<wgpu::TextureFormat> {
        use wgpu::TextureFormat as W;

        Some(match self {
            Self::Undefined => return None,

            // A8B8G8R8 PACK32 has the same memory layout as R8G8B8A8
            // on little-endian targets, so they share wgpu formats.
            Self::R8G8B8A8_SINT | Self::A8B8G8R8_SINT_PACK32 => W::Rgba8Sint,
            Self::R8G8B8A8_UINT | Self::A8B8G8R8_UINT_PACK32 => W::Rgba8Uint,
            Self::R8G8B8A8_UNORM | Self::A8B8G8R8_UNORM_PACK32 => W::Rgba8Unorm,
            Self::R8G8B8A8_SNORM | Self::A8B8G8R8_SNORM_PACK32 => W::Rgba8Snorm,
            Self::R8G8B8A8_SRGB => W::Rgba8UnormSrgb,

            Self::R16G16B16A16_SFLOAT => W::Rgba16Float,
            Self::R16G16B16A16_SINT => W::Rgba16Sint,
            Self::R16G16B16A16_UINT => W::Rgba16Uint,

            Self::R32_SFLOAT => W::R32Float,
            Self::R32_SINT => W::R32Sint,
            Self::R32_UINT => W::R32Uint,

            Self::R32G32_SFLOAT => W::Rg32Float,
            Self::R32G32_SINT => W::Rg32Sint,
            Self::R32G32_UINT => W::Rg32Uint,

            Self::R32G32B32A32_SFLOAT => W::Rgba32Float,
            Self::R32G32B32A32_SINT => W::Rgba32Sint,
            Self::R32G32B32A32_UINT => W::Rgba32Uint,
        })
    }
}

#[repr(C)]
pub struct TextureOptions {
    _data: [u8; 0],
    _marker: PhantomData<(*mut u8, PhantomPinned)>,
}

unsafe extern "C" {
    pub fn texture_options_get_texture(o: *const TextureOptions) -> *mut Texture;
    pub fn texture_options_get_source(
        o: *const TextureOptions,
        x: *mut f32,
        y: *mut f32,
        width: *mut f32,
        height: *mut f32,
    );
    pub fn texture_options_get_dest(
        o: *const TextureOptions,
        x: *mut f32,
        y: *mut f32,
        width: *mut f32,
        height: *mut f32,
    );
    pub fn texture_options_get_tint(
        o: *const TextureOptions,
        r: *mut f32,
        g: *mut f32,
        b: *mut f32,
        a: *mut f32,
    );
    pub fn texture_options_get_flip(o: *const TextureOptions, x: *mut bool, y: *mut bool);
    pub fn texture_options_get_origin(o: *const TextureOptions, x: *mut f32, y: *mut f32);
    pub fn texture_options_get_rotation(o: *const TextureOptions) -> f64;

    pub fn texture_options_get_vec_count(o: *const TextureOptions) -> usize;
    pub fn texture_options_get_vec(
        o: *const TextureOptions,
        index: usize,
        x: *mut f32,
        y: *mut f32,
        u: *mut f32,
        v: *mut f32,
        r: *mut f32,
        g: *mut f32,
        b: *mut f32,
        a: *mut f32,
    ) -> bool;

    pub fn texture_options_get_indices(o: *const TextureOptions, len: *mut usize) -> *const u16;
}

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
    pub create: Option<unsafe extern "C" fn(width: i32, height: i32) -> *mut Renderer>,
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
            data: *const u8,
            size: usize,
        ),
    >,
    pub draw_texture_opt:
        Option<unsafe extern "C" fn(this: *mut Renderer, options: *const TextureOptions)>,
    pub gpu_num: Option<unsafe extern "C" fn(this: *mut Renderer) -> usize>,
    pub screenshot: Option<unsafe extern "C" fn(this: *mut Renderer, callback: fn(*mut ir_image))>,
}

impl Renderer {
    pub unsafe extern "C" fn create(width: i32, height: i32) -> *mut Self {
        let instance = wgpu::Instance::new(wgpu::InstanceDescriptor {
            backends: wgpu::Backends::BROWSER_WEBGPU | wgpu::Backends::GL,
            ..wgpu::InstanceDescriptor::new_without_display_handle()
        });

        let surface = unsafe {
            instance.create_surface_unsafe(wgpu::SurfaceTargetUnsafe::RawHandle {
                raw_display_handle: Some(RawDisplayHandle::Web(WebDisplayHandle::new())),
                raw_window_handle: RawWindowHandle::Web(WebWindowHandle::new(1)),
            })
        }
        .unwrap();

        let adapter = pollster::block_on(instance.request_adapter(&wgpu::RequestAdapterOptions {
            compatible_surface: Some(&surface),
            ..Default::default()
        }))
        .unwrap();

        let (device, queue) = pollster::block_on(adapter.request_device(&wgpu::DeviceDescriptor {
            required_limits:
                wgpu::Limits::downlevel_webgl2_defaults().using_resolution(adapter.limits()),
            ..Default::default()
        }))
        .unwrap();

        let config = surface
            .get_default_config(&adapter, width as u32, height as u32)
            .unwrap();
        surface.configure(&device, &config);

        Box::leak(Box::new(Self {
            device,
            surface,
            queue,
            config,
            frame: None,

            cur_shader: None,
        })) as *mut _
    }

    pub unsafe extern "C" fn begin_rendering(this: *mut Self) {
        let mut surface_texture = match (*this).surface.get_current_texture() {
            wgpu::CurrentSurfaceTexture::Success(surface_texture)
            | wgpu::CurrentSurfaceTexture::Suboptimal(surface_texture) => Some(surface_texture),
            _ => None,
        };

        if let Some(surface_texture) = surface_texture.take() {
            let view = surface_texture.texture.create_view(&Default::default());
            let encoder = (*this).device.create_command_encoder(&Default::default());

            (*this).frame = Some(Frame {
                surface_texture: surface_texture,
                encoder,
                view,
            })
        }
    }

    pub unsafe extern "C" fn end_rendering(this: *mut Self) {
        let this = this.as_mut().unwrap();
        if let Some(frame) = this.frame.take() {
            this.queue.submit([frame.encoder.finish()]);

            this.queue.present(frame.surface_texture);
        }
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
        if let Some(frame) = (*this).frame.as_mut() {
            frame
                .encoder
                .begin_render_pass(&wgpu::RenderPassDescriptor {
                    color_attachments: &[Some(wgpu::RenderPassColorAttachment {
                        view: &frame.view,
                        depth_slice: None,
                        resolve_target: None,
                        ops: wgpu::Operations {
                            load: wgpu::LoadOp::Clear(wgpu::Color {
                                r: r as f64 / 255.0,
                                g: g as f64 / 255.0,
                                b: b as f64 / 255.0,
                                a: a as f64 / 255.0,
                            }),
                            store: wgpu::StoreOp::Store,
                        },
                    })],
                    ..Default::default()
                });
        }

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
        let image = image::ImageBuffer::from_raw_bgra(
            (*image).width,
            (*image).height,
            (*image).to_real_u8().samples,
        )
        .unwrap();

        let bytes = image.as_bytes();

        let tex = Renderer::load_texture_blank_ex(
            this,
            image.width(),
            image.height(),
            0,
            TextureFormat::R8G8B8A8_SRGB,
        );

        Renderer::update_texture(this, tex, bytes.as_ptr(), bytes.len());

        tex
    }

    pub unsafe extern "C" fn load_texture_blank_ex(
        this: *mut Self,
        width: u32,
        height: u32,
        _length: u32,
        format: TextureFormat,
    ) -> *mut Texture {
        let texture = (*this).device.create_texture(&wgpu::TextureDescriptor {
            label: None,
            size: wgpu::Extent3d {
                width: width,
                height: height,
                depth_or_array_layers: 1,
            },
            mip_level_count: 1,
            sample_count: 1,
            dimension: wgpu::TextureDimension::D2,
            format: format
                .to_wgpu()
                .unwrap_or(wgpu::TextureFormat::Rgba8UnormSrgb),
            usage: wgpu::TextureUsages::TEXTURE_BINDING
                | wgpu::TextureUsages::COPY_DST
                | wgpu::TextureUsages::RENDER_ATTACHMENT,
            view_formats: &[],
            texture_binding_view_dimension: None,
        });
        let view = texture.create_view(&Default::default());

        Box::leak(Box::new(Texture { texture, view }))
    }

    pub unsafe extern "C" fn update_texture(
        this: *mut Self,
        texture: *mut Texture,
        data: *const u8,
        size: usize,
    ) {
        let texture = texture.as_ref().unwrap();

        let pixels = std::slice::from_raw_parts(data, size);

        let size = texture.texture.size();
        (*this).queue.write_texture(
            texture.texture.as_image_copy(),
            pixels, // length = width * height * 4
            wgpu::TexelCopyBufferLayout {
                offset: 0,
                bytes_per_row: Some(4 * size.width),
                rows_per_image: Some(size.height),
            },
            size,
        );
    }

    pub unsafe extern "C" fn draw_texture_opt(this: *mut Self, options: *const TextureOptions) {
        // unimplemented!("draw_texture_opt")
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
    (*pfn).create = Some(Renderer::create);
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

#[unsafe(no_mangle)]
unsafe extern "C" fn il_wgpu_new_shader(
    this: *mut Renderer,
    vert_data: *const u32,
    vert_len: usize,
    frag_data: *const u32,
    frag_len: usize,
) -> *mut Shader {
    let vert = std::slice::from_raw_parts(vert_data, vert_len);
    let frag = std::slice::from_raw_parts(frag_data, frag_len);

    let scope = (*this)
        .device
        .push_error_scope(wgpu::ErrorFilter::Validation);
    let vert_module = (*this)
        .device
        .create_shader_module(wgpu::ShaderModuleDescriptor {
            label: None,
            source: wgpu::ShaderSource::SpirV(std::borrow::Cow::Borrowed(vert)),
        });
    if let Some(err) = pollster::block_on(scope.pop()) {
        let comp_info = pollster::block_on(vert_module.get_compilation_info());
        panic!(
            "{} compiling vertex shader: {}",
            err,
            comp_info
                .messages
                .iter()
                .map(|f| f.message.clone())
                .collect::<Vec<_>>()
                .join("\n")
        );
    }
    let scope = (*this)
        .device
        .push_error_scope(wgpu::ErrorFilter::Validation);
    let frag_module = (*this)
        .device
        .create_shader_module(wgpu::ShaderModuleDescriptor {
            label: None,
            source: wgpu::ShaderSource::SpirV(std::borrow::Cow::Borrowed(frag)),
        });
    if let Some(err) = pollster::block_on(scope.pop()) {
        let comp_info = pollster::block_on(frag_module.get_compilation_info());
        panic!(
            "{} compiling fragment shader: {}",
            err,
            comp_info
                .messages
                .iter()
                .map(|f| f.message.clone())
                .collect::<Vec<_>>()
                .join("\n")
        );
    }

    Box::leak(Box::new(Shader {
        vert: vert_module,
        frag: frag_module,
    }))
}
