use std::{
    cell::RefCell,
    collections::{BTreeMap, HashMap},
    marker::{PhantomData, PhantomPinned},
    ptr::{null, null_mut},
    rc::Rc,
    time::{Duration, Instant},
};

use wgpu::{
    AddressMode, Backends, BindGroupDescriptor, BindGroupEntry, BindGroupLayout,
    BindGroupLayoutDescriptor, BindGroupLayoutEntry, BindingResource, BindingType, BlendComponent,
    BlendFactor, BlendOperation, BlendState, Buffer, BufferBindingType, BufferUsages, Color,
    ColorTargetState, ColorWrites, CurrentSurfaceTexture, Device, ErrorFilter, Extent3d,
    FilterMode, FragmentState, IndexFormat, Instance, InstanceDescriptor, Limits, LoadOp,
    Operations, Origin3d, PipelineLayout, PipelineLayoutDescriptor, Queue,
    RenderPassColorAttachment, RenderPassDescriptor, RenderPipeline, RenderPipelineDescriptor,
    Sampler, SamplerBindingType, ShaderModule, ShaderModuleDescriptor, ShaderSource, ShaderStages,
    StoreOp, Surface, SurfaceConfiguration, SurfaceTargetUnsafe, SurfaceTexture,
    TexelCopyBufferLayout, TextureDimension, TextureUsages, TextureView, VertexBufferLayout,
    VertexState, VertexStepMode, naga,
    rwh::{RawDisplayHandle, RawWindowHandle, WebDisplayHandle, WebWindowHandle},
    util::{BufferInitDescriptor, DeviceExt},
    vertex_attr_array,
};

use crate::image::{ir_image, ir_load_from_raw};

type Vertex = [f32; 9]; // Position (3) + color (4) + texture coordinate (2) = 9

const IDENTITY_MATRIX: [f32; 16] = [
    1.0, 0.0, 0.0, 0.0, //
    0.0, 1.0, 0.0, 0.0, //
    0.0, 0.0, 1.0, 0.0, //
    0.0, 0.0, 0.0, 1.0, //
];

const PROJ_BINDING: u32 = 2;

pub struct Renderer {
    surface: Surface<'static>,
    device: Device,
    queue: Queue,
    config: SurfaceConfiguration,

    frame: Option<Frame>,
    commands: Vec<Command>,
    targets: Vec<Target>,

    default_shader: *mut Shader,
    cur_shader: *mut Shader,
    white: Texture,
    proj: Buffer,

    frame_start: Instant,
    min_frame_time: Duration,
    fps: i64,
}

struct Frame {
    surface_texture: SurfaceTexture,
    view: TextureView,
}

#[derive(Clone)]
struct Target {
    view: TextureView,
    texture: wgpu::Texture,
    width: u32,
    height: u32,
}

enum Command {
    Clear(Target, Color),
    Draw(Draws),
}

struct Draws {
    target: Target,
    shader: *mut Shader,
    view: TextureView,
    sampler: Sampler,
    uniforms: Vec<u8>,
    vertices: Vec<Vertex>,
    indices: Vec<u32>,
}

pub struct Texture {
    renderer: *mut Renderer,

    device: Device,
    queue: Queue,
    texture: wgpu::Texture,
    view: TextureView,
    sampler: Sampler,
    filter: TextureFilter,
    wrap: TextureWrap,
    shader: *mut Shader,
    pixels: Vec<u8>,
}

#[derive(Clone, Copy)]
enum Resource {
    Texture,
    Sampler,
    Uniform(u64),
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ShaderVariable {
    data: *const u8,
    size: usize,
}

pub struct Shader {
    vert: ShaderModule,
    frag: ShaderModule,
    bindings: BTreeMap<u32, (Resource, ShaderStages)>,
    layout: BindGroupLayout,
    pipeline_layout: PipelineLayout,
    pipelines: RefCell<HashMap<wgpu::TextureFormat, Rc<RenderPipeline>>>,
    variables: Vec<ShaderVariable>,
}

fn make_sampler(device: &Device, filter: TextureFilter, wrap: TextureWrap) -> Sampler {
    let filter = match filter {
        TextureFilter::Point => FilterMode::Nearest,
        TextureFilter::Linear => FilterMode::Linear,
    };
    let wrap = match wrap {
        TextureWrap::Repeat => AddressMode::Repeat,
        // webgl doesn't have a 'mirror-once' mode
        TextureWrap::Clamp | TextureWrap::MirrorClamp => AddressMode::ClampToEdge,
        TextureWrap::MirrorRepeat => AddressMode::MirrorRepeat,
    };
    device.create_sampler(&wgpu::SamplerDescriptor {
        address_mode_u: wrap,
        address_mode_v: wrap,
        mag_filter: filter,
        min_filter: filter,
        ..Default::default()
    })
}

fn color(r: f32, g: f32, b: f32, a: f32) -> Color {
    Color {
        r: r as f64 / 255.0,
        g: g as f64 / 255.0,
        b: b as f64 / 255.0,
        a: a as f64 / 255.0,
    }
}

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
}

impl Texture {
    fn new(
        device: &Device,
        queue: &Queue,
        width: u32,
        height: u32,
        format: wgpu::TextureFormat,
    ) -> Self {
        let mut usage =
            TextureUsages::TEXTURE_BINDING | TextureUsages::COPY_DST | TextureUsages::COPY_SRC;
        if matches!(
            format,
            wgpu::TextureFormat::Rgba8Unorm | wgpu::TextureFormat::Rgba16Float
        ) {
            usage |= TextureUsages::RENDER_ATTACHMENT;
        }

        let texture = device.create_texture(&wgpu::TextureDescriptor {
            label: None,
            size: Extent3d {
                width: width.max(1),
                height: height.max(1),
                depth_or_array_layers: 1,
            },
            mip_level_count: 1,
            sample_count: 1,
            dimension: TextureDimension::D2,
            format,
            usage,
            view_formats: &[],
            texture_binding_view_dimension: None,
        });
        let view = texture.create_view(&Default::default());
        let (filter, wrap) = (TextureFilter::Linear, TextureWrap::Repeat);

        Self {
            device: device.clone(),
            queue: queue.clone(),
            sampler: make_sampler(device, filter, wrap),
            texture,
            view,
            filter,
            wrap,
            shader: null_mut(),
            pixels: Vec::new(),
            renderer: null_mut(),
        }
    }

    fn upload(&mut self, data: &[u8]) {
        let size = self.texture.size();
        let Some(texel) = self.texture.format().block_copy_size(None) else {
            return;
        };
        let expected = (size.width * size.height * texel) as usize;
        if data.len() < expected {
            println!(
                "update_texture: got {} bytes, texture needs {expected}",
                data.len()
            );
            return;
        }
        self.pixels = data[..expected].to_vec();
        self.queue.write_texture(
            self.texture.as_image_copy(),
            &self.pixels,
            TexelCopyBufferLayout {
                offset: 0,
                bytes_per_row: Some(texel * size.width),
                rows_per_image: Some(size.height),
            },
            size,
        );
    }

    unsafe fn flush_pending(&self) {
        (*self.renderer).submit();
    }

    pub unsafe extern "C" fn destroy(this: *mut Self) {
        std::mem::drop(Box::from_raw(this));
    }

    pub unsafe extern "C" fn width(this: *mut Self) -> i32 {
        (*this).texture.width() as i32
    }

    pub unsafe extern "C" fn height(this: *mut Self) -> i32 {
        (*this).texture.height() as i32
    }

    pub unsafe extern "C" fn set_filter(this: *mut Self, filter: TextureFilter) {
        (*this).filter = filter;
        (*this).sampler = make_sampler(&(*this).device, (*this).filter, (*this).wrap);
    }

    pub unsafe extern "C" fn set_wrap(this: *mut Self, wrap: TextureWrap) {
        (*this).wrap = wrap;
        (*this).sampler = make_sampler(&(*this).device, (*this).filter, (*this).wrap);
    }

    pub unsafe extern "C" fn set_shader(this: *mut Self, shader: *mut Shader) {
        (*this).shader = shader;
    }

    pub unsafe extern "C" fn copy_texture(
        this: *mut Self,
        dst: *mut Texture,
        source_x: f32,
        source_y: f32,
        dest_x: f32,
        dest_y: f32,
    ) {
        if dst.is_null() || dst == this {
            return;
        }
        let (src, dst) = (&*this, &*dst);
        if src.texture.format() != dst.texture.format() {
            println!("copy_texture: formats differ");
            return;
        }
        let (sx, sy) = (source_x.max(0.0) as u32, source_y.max(0.0) as u32);
        let (dx, dy) = (dest_x.max(0.0) as u32, dest_y.max(0.0) as u32);
        let width = src
            .texture
            .width()
            .saturating_sub(sx)
            .min(dst.texture.width().saturating_sub(dx));
        let height = src
            .texture
            .height()
            .saturating_sub(sy)
            .min(dst.texture.height().saturating_sub(dy));
        if width == 0 || height == 0 {
            return;
        }

        src.flush_pending();

        let mut encoder = src.device.create_command_encoder(&Default::default());
        let mut from = src.texture.as_image_copy();
        from.origin = Origin3d { x: sx, y: sy, z: 0 };
        let mut to = dst.texture.as_image_copy();
        to.origin = Origin3d { x: dx, y: dy, z: 0 };
        encoder.copy_texture_to_texture(
            from,
            to,
            Extent3d {
                width: width as u32,
                height: height as u32,
                depth_or_array_layers: 1,
            },
        );
        src.queue.submit([encoder.finish()]);
    }

    pub unsafe extern "C" fn to_image(this: *mut Self) -> *mut ir_image {
        if (*this).texture.format() != wgpu::TextureFormat::Rgba8Unorm || (*this).pixels.is_empty()
        {
            return null_mut();
        }
        ir_load_from_raw(
            (*this).texture.width(),
            (*this).texture.height(),
            (*this).pixels.as_mut_ptr(),
            (*this).pixels.len(),
        )
    }
}

impl Renderer {
    pub unsafe extern "C" fn create(width: i32, height: i32) -> *mut Self {
        let instance = Instance::new(InstanceDescriptor {
            backends: Backends::BROWSER_WEBGPU | Backends::GL,
            ..InstanceDescriptor::new_without_display_handle()
        });

        let surface = instance
            .create_surface_unsafe(SurfaceTargetUnsafe::RawHandle {
                raw_display_handle: Some(RawDisplayHandle::Web(WebDisplayHandle::new())),
                raw_window_handle: RawWindowHandle::Web(WebWindowHandle::new(1)),
            })
            .expect("create surface");

        let adapter = pollster::block_on(instance.request_adapter(&wgpu::RequestAdapterOptions {
            compatible_surface: Some(&surface),
            ..Default::default()
        }))
        .expect("no adapter");

        let (device, queue) = pollster::block_on(adapter.request_device(&wgpu::DeviceDescriptor {
            required_limits: Limits::downlevel_webgl2_defaults().using_resolution(adapter.limits()),
            ..Default::default()
        }))
        .expect("no device");

        let mut config = surface
            .get_default_config(&adapter, width as u32, height as u32)
            .expect("surface unsupported");
        if let Some(format) = surface
            .get_capabilities(&adapter)
            .formats
            .into_iter()
            .find(|f| f.remove_srgb_suffix() == *f)
        {
            config.format = format;
        }
        surface.configure(&device, &config);

        let mut white = Texture::new(&device, &queue, 1, 1, wgpu::TextureFormat::Rgba8Unorm);
        white.upload(&[255; 4]);

        let proj = device.create_buffer_init(&wgpu::util::BufferInitDescriptor {
            label: None,
            contents: &IDENTITY_MATRIX
                .iter()
                .flat_map(|f| f.to_ne_bytes())
                .collect::<Vec<_>>(),
            usage: BufferUsages::UNIFORM,
        });

        Box::into_raw(Box::new(Self {
            surface,
            device,
            queue,
            config,
            frame: None,
            commands: Vec::new(),
            targets: Vec::new(),
            default_shader: null_mut(),
            cur_shader: null_mut(),
            white,
            proj,
            frame_start: Instant::now(),
            min_frame_time: Duration::ZERO,
            fps: 0,
        }))
    }

    fn target_texture(&self) -> Option<Target> {
        if let Some(target) = self.targets.last() {
            return Some(target.clone());
        }
        self.frame.as_ref().map(|frame| Target {
            view: frame.view.clone(),
            texture: frame.surface_texture.texture.clone(),
            width: self.config.width,
            height: self.config.height,
        })
    }

    unsafe fn submit(&mut self) {
        if self.commands.is_empty() {
            return;
        }
        let commands = std::mem::take(&mut self.commands);
        let mut encoder = self.device.create_command_encoder(&Default::default());

        for command in &commands {
            let (target, load) = match command {
                Command::Clear(target, color) => (target, LoadOp::Clear(*color)),
                Command::Draw(batch) => (&batch.target, LoadOp::Load),
            };
            let mut pass = encoder.begin_render_pass(&RenderPassDescriptor {
                color_attachments: &[Some(RenderPassColorAttachment {
                    view: &target.view,
                    depth_slice: None,
                    resolve_target: None,
                    ops: Operations {
                        load,
                        store: StoreOp::Store,
                    },
                })],
                ..Default::default()
            });

            let Command::Draw(batch) = command else {
                continue;
            };
            let shader = &*batch.shader;

            let uniform = shader
                .bindings
                .iter()
                .filter_map(|(binding, (res, _))| match res {
                    Resource::Uniform(size) if *binding != PROJ_BINDING => Some(*size),
                    _ => None,
                })
                .max()
                .map(|size| {
                    let mut data = batch.uniforms.clone();
                    // webgl requires uniform blocks be a multiple of 16 bytes
                    data.resize(data.len().max(size as usize).next_multiple_of(16), 0);
                    self.device.create_buffer_init(&BufferInitDescriptor {
                        label: None,
                        contents: &data,
                        usage: BufferUsages::UNIFORM,
                    })
                });

            let entries: Vec<_> = shader
                .bindings
                .iter()
                .map(|(&binding, (res, _))| BindGroupEntry {
                    binding,
                    resource: match res {
                        Resource::Texture => BindingResource::TextureView(&batch.view),
                        Resource::Sampler => BindingResource::Sampler(&batch.sampler),
                        Resource::Uniform(_) if binding == PROJ_BINDING => {
                            self.proj.as_entire_binding()
                        }
                        Resource::Uniform(_) => uniform.as_ref().unwrap().as_entire_binding(),
                    },
                })
                .collect();
            let bind_group = self.device.create_bind_group(&BindGroupDescriptor {
                label: None,
                layout: &shader.layout,
                entries: &entries,
            });

            let vertex_bytes: Vec<u8> = batch
                .vertices
                .iter()
                .flatten()
                .flat_map(|f| f.to_ne_bytes())
                .collect();
            let index_bytes: Vec<u8> = batch.indices.iter().flat_map(|i| i.to_ne_bytes()).collect();
            let vertices = self.device.create_buffer_init(&BufferInitDescriptor {
                label: None,
                contents: &vertex_bytes,
                usage: BufferUsages::VERTEX,
            });
            let indices = self.device.create_buffer_init(&BufferInitDescriptor {
                label: None,
                contents: &index_bytes,
                usage: BufferUsages::INDEX,
            });

            /* create or get pipeline */
            let pipeline = {
                let format = target.texture.format();

                if let Some(pipeline) = shader.pipelines.borrow().get(&format) {
                    pipeline.clone()
                } else {
                    let pipeline = self
                        .device
                        .create_render_pipeline(&RenderPipelineDescriptor {
                            label: None,
                            layout: Some(&shader.pipeline_layout),
                            vertex: VertexState {
                                module: &shader.vert,
                                entry_point: Some("main"),
                                compilation_options: Default::default(),
                                buffers: &[Some(VertexBufferLayout {
                                    array_stride: size_of::<Vertex>() as u64,
                                    step_mode: VertexStepMode::Vertex,
                                    attributes: &vertex_attr_array![
                                        0 => Float32x3, /* position */
                                        1 => Float32x4, /* color */
                                        2 => Float32x2  /* tex coord */
                                    ],
                                })],
                            },
                            fragment: Some(FragmentState {
                                module: &shader.frag,
                                entry_point: Some("main"),
                                compilation_options: Default::default(),
                                targets: &[Some(ColorTargetState {
                                    format,
                                    blend: Some(BlendState {
                                        color: BlendComponent {
                                            src_factor: BlendFactor::SrcAlpha,
                                            dst_factor: BlendFactor::OneMinusSrcAlpha,
                                            operation: BlendOperation::Add,
                                        },
                                        alpha: BlendComponent::OVER,
                                    }),
                                    write_mask: ColorWrites::ALL,
                                })],
                            }),
                            primitive: Default::default(),
                            depth_stencil: None,
                            multisample: Default::default(),
                            multiview_mask: None,
                            cache: None,
                        });
                    let pipeline = Rc::new(pipeline);
                    shader
                        .pipelines
                        .borrow_mut()
                        .insert(format, pipeline.clone());
                    pipeline
                }
            };

            pass.set_pipeline(&pipeline);
            pass.set_bind_group(0, &bind_group, &[]);
            pass.set_vertex_buffer(0, vertices.slice(..));
            pass.set_index_buffer(indices.slice(..), IndexFormat::Uint32);
            pass.draw_indexed(0..batch.indices.len() as u32, 0, 0..1);
        }

        self.queue.submit([encoder.finish()]);
    }

    pub unsafe extern "C" fn begin_rendering(this: *mut Self) {
        (*this).frame_start = Instant::now();

        (*this).frame = match (*this).surface.get_current_texture() {
            CurrentSurfaceTexture::Success(surface_texture)
            | CurrentSurfaceTexture::Suboptimal(surface_texture) => Some(Frame {
                view: surface_texture.texture.create_view(&Default::default()),
                surface_texture,
            }),
            CurrentSurfaceTexture::Outdated | CurrentSurfaceTexture::Lost => {
                (*this).surface.configure(&(*this).device, &(*this).config);
                None
            }
            _ => None,
        };
    }

    pub unsafe extern "C" fn end_rendering(this: *mut Self) {
        (*this).submit();
        if let Some(frame) = (*this).frame.take() {
            (*this).queue.present(frame.surface_texture);
        }

        while (*this).frame_start.elapsed() < (*this).min_frame_time {
            std::hint::spin_loop();
        }
        let elapsed = (*this).frame_start.elapsed().as_secs_f64();
        if elapsed > 0.0 {
            (*this).fps = (1.0 / elapsed).round() as i64;
        }
    }

    pub unsafe extern "C" fn begin_texture_render(this: *mut Self, target: *mut Texture) {
        (*target).renderer = this;
        (*this).targets.push(Target {
            view: (*target).view.clone(),
            texture: (*target).texture.clone(),
            width: (*target).texture.width(),
            height: (*target).texture.height(),
        });
    }

    pub unsafe extern "C" fn end_texture_render(this: *mut Self) {
        if (*this).targets.pop().is_some() {
            (*this).submit();
        }
    }

    pub unsafe extern "C" fn set_shader(this: *mut Self, shader: *mut Shader) {
        (*this).cur_shader = shader;
    }

    pub unsafe extern "C" fn reset_shader(this: *mut Self) {
        (*this).cur_shader = null_mut();
    }

    pub unsafe extern "C" fn clear_background(this: *mut Self, r: f32, g: f32, b: f32, a: f32) {
        if let Some(target) = (*this).target_texture() {
            (*this)
                .commands
                .push(Command::Clear(target, color(r, g, b, a)));
        }
    }

    pub unsafe extern "C" fn fps(this: *mut Self) -> i64 {
        (*this).fps
    }

    pub unsafe extern "C" fn set_target_fps(this: *mut Self, fps: i64) {
        (*this).min_frame_time = Duration::from_secs_f64(1.0 / fps as f64);
    }

    pub unsafe extern "C" fn load_texture_from_image(
        this: *mut Self,
        image: *mut ir_image,
    ) -> *mut Texture {
        let (width, height) = ((*image).width, (*image).height);
        let tex =
            Renderer::load_texture_blank_ex(this, width, height, 0, TextureFormat::R8G8B8A8_SRGB);
        (*tex).upload((*image).to_real_u8().samples);
        tex
    }

    pub unsafe extern "C" fn load_texture_blank_ex(
        this: *mut Self,
        width: u32,
        height: u32,
        _length: u32,
        format: TextureFormat,
    ) -> *mut Texture {
        let format = match format.to_wgpu() {
            None | Some(wgpu::TextureFormat::Rgba8UnormSrgb) => wgpu::TextureFormat::Rgba8Unorm,
            Some(format) => format,
        };
        let mut texture = Texture::new(&(*this).device, &(*this).queue, width, height, format);
        texture.renderer = this;
        Box::into_raw(Box::new(texture))
    }

    pub unsafe extern "C" fn update_texture(
        this: *mut Self,
        texture: *mut Texture,
        data: *const u8,
        size: usize,
    ) {
        if data.is_null() {
            return;
        }
        (*this).submit();
        (*texture).upload(std::slice::from_raw_parts(data, size));
    }

    pub unsafe extern "C" fn draw_texture_opt(this: *mut Self, options: *const TextureOptions) {
        let Some(target) = (*this).target_texture() else {
            return;
        };

        let texture_ptr = texture_options_get_texture(options);
        let texture = texture_ptr.as_ref().unwrap_or(&(*this).white);

        let shader = [texture.shader, (*this).cur_shader, (*this).default_shader]
            .into_iter()
            .find(|s| !s.is_null());
        if let None = shader {
            return;
        };
        let shader = shader.unwrap();

        let (mut r, mut g, mut b, mut a) = (0.0, 0.0, 0.0, 0.0);
        let (tw, th) = (
            texture.texture.width() as f32,
            texture.texture.height() as f32,
        );
        let (w, h) = (target.width as f32, target.height as f32);

        let ndc = |x: f32, y: f32| [x / w * 2.0 - 1.0, 1.0 - y / h * 2.0, 0.0];

        let mut vertices: Vec<Vertex> = Vec::new();
        let mut indices: Vec<u32> = Vec::new();
        let count = texture_options_get_vec_count(options);

        if count == 0 {
            let (mut sx, mut sy, mut sw, mut sh) = (0.0, 0.0, 0.0, 0.0);
            let (mut dx, mut dy, mut dw, mut dh) = (0.0, 0.0, 0.0, 0.0);
            let (mut ox, mut oy) = (0.0, 0.0);
            let (mut flip_x, mut flip_y) = (false, false);
            texture_options_get_source(options, &mut sx, &mut sy, &mut sw, &mut sh);
            texture_options_get_dest(options, &mut dx, &mut dy, &mut dw, &mut dh);
            texture_options_get_origin(options, &mut ox, &mut oy);
            texture_options_get_flip(options, &mut flip_x, &mut flip_y);
            texture_options_get_tint(options, &mut r, &mut g, &mut b, &mut a);
            let (sin, cos) = (texture_options_get_rotation(options) as f32).sin_cos();

            let (mut u0, mut u1) = (sx / tw, (sx + sw) / tw);
            let (mut v0, mut v1) = (sy / th, (sy + sh) / th);
            if flip_x {
                std::mem::swap(&mut u0, &mut u1);
            }
            if flip_y {
                std::mem::swap(&mut v0, &mut v1);
            }

            for (cx, cy, u, v) in [
                (0.0, 0.0, u0, v0),
                (dw, 0.0, u1, v0),
                (dw, dh, u1, v1),
                (0.0, dh, u0, v1),
            ] {
                let (lx, ly) = (cx - ox, cy - oy);
                let p = ndc(dx + lx * cos - ly * sin, dy + lx * sin + ly * cos);
                vertices.push([
                    p[0],
                    p[1],
                    p[2],
                    r / 255.0,
                    g / 255.0,
                    b / 255.0,
                    a / 255.0,
                    u,
                    v,
                ]);
            }
            indices.extend([0, 1, 2, 2, 3, 0]);
        } else {
            for i in 0..count {
                let (mut x, mut y) = (0.0, 0.0);
                if !texture_options_get_vec(
                    options, i, &mut x, &mut y, &mut r, &mut g, &mut b, &mut a,
                ) {
                    return;
                }
                let p = ndc(x, y);
                vertices.push([
                    p[0],
                    p[1],
                    p[2],
                    r / 255.0,
                    g / 255.0,
                    b / 255.0,
                    a / 255.0,
                    x / tw,
                    y / th,
                ]);
            }
            let mut len = 0;
            let data = texture_options_get_indices(options, &mut len);
            if data == null() || len == 0 {
                return;
            }
            indices.extend(
                std::slice::from_raw_parts(data, len)
                    .iter()
                    .map(|&i| i as u32),
            );
            if indices.iter().any(|&i| i as usize >= count) {
                return;
            }
        }

        let mut uniforms = Vec::new();
        for var in &(*shader).variables {
            uniforms.extend_from_slice(std::slice::from_raw_parts(var.data, var.size));
        }

        if let Some(Command::Draw(last)) = (*this).commands.last_mut()
            && last.shader == shader
            && last.target.view == target.view
            && last.view == texture.view
            && last.sampler == texture.sampler
            && last.uniforms == uniforms
        {
            let base = last.vertices.len() as u32;
            last.vertices.extend(vertices);
            last.indices.extend(indices.into_iter().map(|i| i + base));
            return;
        }

        (*this).commands.push(Command::Draw(Draws {
            target,
            shader,
            view: texture.view.clone(),
            sampler: texture.sampler.clone(),
            uniforms,
            vertices,
            indices,
        }));
    }

    pub unsafe extern "C" fn gpu_num(_this: *mut Self) -> usize {
        /* does wgpu even let us use multiple gpus? lmao */
        1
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
unsafe extern "C" fn il_wgpu_set_default_shader(this: *mut Renderer, shader: *mut Shader) {
    (*this).default_shader = shader;
}

fn load_stage(
    device: &Device,
    words: &[u32],
    stage: ShaderStages,
    bindings: &mut BTreeMap<u32, (Resource, ShaderStages)>,
) -> ShaderModule {
    let bytes: Vec<u8> = words.iter().flat_map(|w| w.to_le_bytes()).collect();
    let options = naga::front::spv::Options {
        adjust_coordinate_space: false,
        ..Default::default()
    };
    let mut module = naga::front::spv::parse_u8_slice(&bytes, &options)
        .unwrap_or_else(|e| panic!("{stage:?} shader: {e}"));

    let globals: Vec<_> = module
        .global_variables
        .iter()
        .filter_map(|(_, v)| Some((v.binding?, v.space, v.ty)))
        .collect();
    for (binding, space, ty) in globals {
        let resource = match module.types[ty].inner.clone() {
            naga::TypeInner::Image { .. } => Resource::Texture,
            naga::TypeInner::Sampler { .. } => Resource::Sampler,
            naga::TypeInner::Struct { members, span } if space == naga::AddressSpace::Uniform => {
                // webgl requires that uniform block sizes be multiples of 16
                let padded = span.next_multiple_of(16);
                if padded != span {
                    let name = module.types[ty].name.clone();
                    module.types.replace(
                        ty,
                        naga::Type {
                            name,
                            inner: naga::TypeInner::Struct {
                                members,
                                span: padded,
                            },
                        },
                    );
                }
                Resource::Uniform(padded as u64)
            }
            _ => panic!("unsupported resource at binding {}", binding.binding),
        };
        bindings
            .entry(binding.binding)
            .and_modify(|(_, stages)| *stages |= stage)
            .or_insert((resource, stage));
    }

    let scope = device.push_error_scope(ErrorFilter::Validation);
    let module = device.create_shader_module(ShaderModuleDescriptor {
        label: None,
        source: ShaderSource::Naga(std::borrow::Cow::Owned(module)),
    });
    if let Some(err) = pollster::block_on(scope.pop()) {
        panic!("{stage:?} shader: {err}");
    }
    module
}

#[unsafe(no_mangle)]
unsafe extern "C" fn il_wgpu_new_shader(
    this: *mut Renderer,
    vert_data: *const u32,
    vert_len: usize,
    frag_data: *const u32,
    frag_len: usize,
    variables: *const ShaderVariable,
    variable_count: usize,
) -> *mut Shader {
    let device = &(*this).device;
    let mut bindings = BTreeMap::new();
    let vert = load_stage(
        device,
        std::slice::from_raw_parts(vert_data, vert_len),
        ShaderStages::VERTEX,
        &mut bindings,
    );
    let frag = load_stage(
        device,
        std::slice::from_raw_parts(frag_data, frag_len),
        ShaderStages::FRAGMENT,
        &mut bindings,
    );

    let entries: Vec<_> = bindings
        .iter()
        .map(|(&binding, &(res, visibility))| BindGroupLayoutEntry {
            binding,
            visibility,
            count: None,
            ty: {
                match res {
                    Resource::Texture => BindingType::Texture {
                        sample_type: wgpu::TextureSampleType::Float { filterable: true },
                        view_dimension: wgpu::TextureViewDimension::D2,
                        multisampled: false,
                    },
                    Resource::Sampler => BindingType::Sampler(SamplerBindingType::Filtering),
                    Resource::Uniform(_) => BindingType::Buffer {
                        ty: BufferBindingType::Uniform,
                        has_dynamic_offset: false,
                        min_binding_size: None,
                    },
                }
            },
        })
        .collect();
    let layout = device.create_bind_group_layout(&BindGroupLayoutDescriptor {
        label: None,
        entries: &entries,
    });
    let pipeline_layout = device.create_pipeline_layout(&PipelineLayoutDescriptor {
        label: None,
        bind_group_layouts: &[Some(&layout)],
        immediate_size: 0,
    });

    let variables = if variable_count == 0 {
        Vec::new()
    } else {
        std::slice::from_raw_parts(variables, variable_count).to_vec()
    };

    Box::into_raw(Box::new(Shader {
        vert,
        frag,
        bindings,
        layout,
        pipeline_layout,
        pipelines: RefCell::new(HashMap::new()),
        variables,
    }))
}
