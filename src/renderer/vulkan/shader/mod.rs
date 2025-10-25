use std::{
    ffi::{CStr, CString},
    os::raw::c_char,
};
use vulkanalia::vk::{
    self, CullModeFlags, DeviceV1_0, FrontFace, Handle, HasBuilder, ImageLayout, PipelineCache,
    PipelineStageFlags, PolygonMode, VertexInputAttributeDescription,
};

use crate::{MAX_FRAMES_IN_FLIGHT, setup::VSetup};

#[repr(C)]
#[allow(non_camel_case_types)]
struct frametexture_data {
    tex: vk::Image,
    sampler: vk::Sampler,
    image_view: vk::ImageView,
}

#[repr(C)]
#[allow(non_camel_case_types)]
struct shader_data {
    bytes: *mut u32,
    size: i32,
}
unsafe extern "C" {
    // shader_data glsl_to_spirv_vulkan(glslang_stage_t stage, const char *shader_src);
    fn __glsl_to_spirv_vulkan(stage: i32, shader_src: *const c_char) -> shader_data;

    fn vertex_binding_desc() -> vk::VertexInputBindingDescription;
    fn vertex_attr_desc(
        a: *mut vk::VertexInputAttributeDescription,
        b: *mut vk::VertexInputAttributeDescription,
        c: *mut vk::VertexInputAttributeDescription,
    );
}

// vertex: 0
// fragment: 4
pub fn glsl_to_spirv_vulkan(stage: i32, shader_src: String) -> Vec<u32> {
    let c_shader_src = CString::new(shader_src).unwrap();
    let data = unsafe { __glsl_to_spirv_vulkan(stage, c_shader_src.as_ptr()) };

    let slice = unsafe { std::slice::from_raw_parts(data.bytes, data.size as usize) };

    return slice.to_vec();

    // We're not caring about freeing that data because we should be switching to a proper rust crate for this anyways, this is just for now.
}

pub struct VulkanShader {
    // variables: HashMap<String>
    vert_buffer: Vec<u32>,
    frag_buffer: Vec<u32>,

    pipeline_layout: Option<vk::PipelineLayout>,
    pipeline: Option<vk::Pipeline>,
    desc_layouts: Vec<vk::DescriptorSetLayout>,
    desc_pool: Option<vk::DescriptorPool>,
    desc_sets: Vec<vk::DescriptorSet>,
    render_pass: Option<vk::RenderPass>,
}

impl VulkanShader {
    fn new(
        vert_shader: String,
        frag_shader: String,
        setup: &mut VSetup,
        extent: vk::Extent2D,
        format: vk::Format,
        frametextures: &[frametexture_data],
    ) -> Self {
        let vert_buffer = glsl_to_spirv_vulkan(0, vert_shader.clone());
        let frag_buffer = glsl_to_spirv_vulkan(4, frag_shader.clone());

        let mut s = Self {
            vert_buffer,
            frag_buffer,
            pipeline_layout: None,
            pipeline: None,
            desc_layouts: vec![],
            desc_pool: None,
            desc_sets: vec![],
            render_pass: None,
        };

        s.setup(setup, extent, format, frametextures);

        s
    }

    fn setup(
        &mut self,
        setup: &mut VSetup,
        extent: vk::Extent2D,
        format: vk::Format,
        frametextures: &[frametexture_data],
    ) {
        let device = setup.logical_device();

        let binding = [vk::DescriptorSetLayoutBinding::builder()
            .binding(0)
            .descriptor_type(vk::DescriptorType::COMBINED_IMAGE_SAMPLER)
            .descriptor_count(1)
            .stage_flags(vk::ShaderStageFlags::FRAGMENT)];
        let mut desc_layout_info = vk::DescriptorSetLayoutCreateInfo::builder().bindings(&binding);

        let desc_layouts = [unsafe {
            device
                .create_descriptor_set_layout(&mut desc_layout_info, None)
                .unwrap()
        }; MAX_FRAMES_IN_FLIGHT as usize];

        let pool_size = [vk::DescriptorPoolSize::builder()
            .descriptor_count(MAX_FRAMES_IN_FLIGHT)
            .type_(vk::DescriptorType::COMBINED_IMAGE_SAMPLER)];

        let mut pool_create = vk::DescriptorPoolCreateInfo::builder()
            .max_sets(MAX_FRAMES_IN_FLIGHT)
            .pool_sizes(&pool_size);

        let desc_pool = unsafe {
            device
                .create_descriptor_pool(&mut pool_create, None)
                .unwrap()
        };

        let alloc_info = vk::DescriptorSetAllocateInfo::builder()
            .descriptor_pool(desc_pool)
            .set_layouts(&desc_layouts);

        let desc_sets = unsafe { device.allocate_descriptor_sets(&alloc_info).unwrap() };

        for i in 0..MAX_FRAMES_IN_FLIGHT as usize {
            let ft = &frametextures[i];
            let img_info = [vk::DescriptorImageInfo::builder()
                .sampler(ft.sampler)
                .image_view(ft.image_view)
                .image_layout(ImageLayout::GENERAL)];

            let desc_write = vk::WriteDescriptorSet::builder()
                .dst_set(desc_sets[i])
                .dst_binding(0)
                .dst_array_element(0)
                .descriptor_type(vk::DescriptorType::COMBINED_IMAGE_SAMPLER)
                .image_info(&img_info);

            let desc_writes = [desc_write];

            unsafe { device.update_descriptor_sets(&desc_writes, &[] as &[vk::CopyDescriptorSet]) };
        }

        let dynamic_states = [vk::DynamicState::VIEWPORT, vk::DynamicState::SCISSOR];

        let dynamic_state =
            vk::PipelineDynamicStateCreateInfo::builder().dynamic_states(&dynamic_states);

        let vert_create_info = vk::ShaderModuleCreateInfo::builder()
            .code(&self.vert_buffer)
            .code_size(self.vert_buffer.len() * size_of::<u32>());
        let frag_create_info = vk::ShaderModuleCreateInfo::builder()
            .code(&self.frag_buffer)
            .code_size(self.frag_buffer.len() * size_of::<u32>());

        let vert_module = unsafe {
            device
                .create_shader_module(&vert_create_info, None)
                .unwrap()
        };
        let frag_module = unsafe {
            device
                .create_shader_module(&frag_create_info, None)
                .unwrap()
        };

        let vert_shader_stage_info = vk::PipelineShaderStageCreateInfo::builder()
            .stage(vk::ShaderStageFlags::VERTEX)
            .module(vert_module)
            .name(b"main\0");
        let frag_shader_stage_info = vk::PipelineShaderStageCreateInfo::builder()
            .stage(vk::ShaderStageFlags::FRAGMENT)
            .module(frag_module)
            .name(b"main\0");

        let shader_stages = [vert_shader_stage_info, frag_shader_stage_info];

        let binding_desc = &[unsafe { vertex_binding_desc() }];

        let mut attr_desc = [
            VertexInputAttributeDescription::default(),
            VertexInputAttributeDescription::default(),
            VertexInputAttributeDescription::default(),
        ];
        unsafe {
            vertex_attr_desc(&mut attr_desc[0], &mut attr_desc[1], &mut attr_desc[2]);
        }

        let vertex_input_info = vk::PipelineVertexInputStateCreateInfo::builder()
            .vertex_binding_descriptions(binding_desc)
            .vertex_attribute_descriptions(&attr_desc);

        let input_assembly = vk::PipelineInputAssemblyStateCreateInfo::builder()
            .topology(vk::PrimitiveTopology::TRIANGLE_LIST)
            .primitive_restart_enable(false);

        let viewport = [vk::Viewport {
            x: 0.0,
            y: 0.0,
            width: extent.width as f32,
            height: extent.height as f32,
            min_depth: 0.0,
            max_depth: 1.0,
        }];

        // we want to draw the entire region
        let scissor = [vk::Rect2D {
            offset: vk::Offset2D { x: 0, y: 0 },
            extent,
        }];

        let viewport_state = vk::PipelineViewportStateCreateInfo::builder()
            .viewport_count(1)
            .viewports(&viewport)
            .scissors(&scissor)
            .scissor_count(1);

        let rasterizer = vk::PipelineRasterizationStateCreateInfo::builder()
            .depth_clamp_enable(false)
            .rasterizer_discard_enable(false)
            .polygon_mode(PolygonMode::FILL)
            .cull_mode(CullModeFlags::NONE)
            .front_face(FrontFace::CLOCKWISE)
            .depth_bias_enable(false)
            .line_width(1.0);

        // no multisampling
        let multisampling = vk::PipelineMultisampleStateCreateInfo::builder()
            .rasterization_samples(vk::SampleCountFlags::_1)
            .sample_shading_enable(false)
            .min_sample_shading(1.0)
            .alpha_to_coverage_enable(false)
            .alpha_to_one_enable(false);

        let color_blend_attachment = [vk::PipelineColorBlendAttachmentState::builder()
            .blend_enable(true)
            .src_color_blend_factor(vk::BlendFactor::SRC_ALPHA)
            .dst_color_blend_factor(vk::BlendFactor::DST_ALPHA)
            .color_blend_op(vk::BlendOp::ADD)
            .src_color_blend_factor(vk::BlendFactor::SRC_ALPHA)
            .dst_color_blend_factor(vk::BlendFactor::DST_ALPHA)
            .alpha_blend_op(vk::BlendOp::ADD)
            .color_write_mask(vk::ColorComponentFlags::all())];

        let color_blending = vk::PipelineColorBlendStateCreateInfo::builder()
            .logic_op_enable(false)
            .logic_op(vk::LogicOp::COPY)
            .attachments(&color_blend_attachment)
            .blend_constants([0.0, 0.0, 0.0, 0.0]);

        let pipeline_layout_info =
            vk::PipelineLayoutCreateInfo::builder().set_layouts(&desc_layouts);

        let pipeline_layout = unsafe {
            device
                .create_pipeline_layout(&pipeline_layout_info, None)
                .unwrap()
        };

        let color_attachment = [vk::AttachmentDescription::builder()
            .format(format)
            .samples(vk::SampleCountFlags::_1)
            .load_op(vk::AttachmentLoadOp::CLEAR)
            .store_op(vk::AttachmentStoreOp::STORE)
            .stencil_load_op(vk::AttachmentLoadOp::CLEAR)
            .stencil_store_op(vk::AttachmentStoreOp::STORE)
            .initial_layout(vk::ImageLayout::UNDEFINED)
            .final_layout(vk::ImageLayout::GENERAL)];

        // We only want to do one subpass, post-processing shit is done by the shader.
        let color_attachment_ref = [vk::AttachmentReference::builder()
            .attachment(0)
            .layout(vk::ImageLayout::GENERAL)];

        let subpass = [vk::SubpassDescription::builder().color_attachments(&color_attachment_ref)];

        let dependency = [vk::SubpassDependency::builder()
            .src_subpass(vk::SUBPASS_EXTERNAL)
            .src_stage_mask(PipelineStageFlags::HOST & PipelineStageFlags::TRANSFER)
            .dst_stage_mask(PipelineStageFlags::HOST & PipelineStageFlags::TRANSFER)
            .dst_access_mask(vk::AccessFlags::COLOR_ATTACHMENT_WRITE)];

        let render_pass_info = vk::RenderPassCreateInfo::builder()
            .attachments(&color_attachment)
            .subpasses(&subpass)
            .dependencies(&dependency);

        let render_pass = unsafe { device.create_render_pass(&render_pass_info, None).unwrap() };

        let pipeline_info = vk::GraphicsPipelineCreateInfo::builder()
            .stage_count(2)
            .stages(&shader_stages)
            .vertex_input_state(&vertex_input_info)
            .input_assembly_state(&input_assembly)
            .viewport_state(&viewport_state)
            .rasterization_state(&rasterizer)
            .multisample_state(&multisampling)
            .color_blend_state(&color_blending)
            .dynamic_state(&dynamic_state)
            .layout(pipeline_layout)
            .render_pass(render_pass)
            .subpass(0);

        let graphics_pipelines = unsafe {
            device
                .create_graphics_pipelines(PipelineCache::null(), &[pipeline_info], None)
                .unwrap()
        }
        .0;

        unsafe { device.destroy_shader_module(frag_module, None) };
        unsafe { device.destroy_shader_module(vert_module, None) };

        self.pipeline_layout = Some(pipeline_layout);
        self.pipeline = Some(graphics_pipelines[0]);
        self.desc_layouts = desc_layouts.to_vec();
        self.desc_pool = Some(desc_pool);
        self.desc_sets = desc_sets.to_vec();
        self.render_pass = Some(render_pass);
    }

    fn pipeline(&self) -> vk::Pipeline {
        self.pipeline.unwrap()
    }
    fn desc_set_size(&self) -> usize {
        self.desc_sets.len()
    }
    fn desc_get(&self, idx: usize) -> vk::DescriptorSet {
        self.desc_sets[idx]
    }
    fn pipeline_layout(&self) -> vk::PipelineLayout {
        self.pipeline_layout.unwrap()
    }
    fn render_pass(&self) -> vk::RenderPass {
        self.render_pass.unwrap()
    }
    fn reload(
        &mut self,
        setup: &mut VSetup,
        extent: vk::Extent2D,
        format: vk::Format,
        frametextures: &[frametexture_data],
    ) {
        self.destroy(setup);
        self.setup(setup, extent, format, frametextures);
    }

    fn destroy(&mut self, setup: &mut VSetup) {
        let device = setup.logical_device();

        unsafe {
            device.destroy_pipeline(self.pipeline.unwrap(), None);
            device.destroy_pipeline_layout(self.pipeline_layout.unwrap(), None);

            device.destroy_descriptor_pool(self.desc_pool.unwrap(), None);
            for desc in &self.desc_layouts {
                device.destroy_descriptor_set_layout(*desc, None);
            }
        }
    }
}

#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_new(
    c_vert_shader: *const c_char,
    c_frag_shader: *const c_char,
    vsetup: *mut VSetup,
    extent: vk::Extent2D,
    format: vk::Format,
    data: *mut frametexture_data,
) -> *mut VulkanShader {
    assert!(!vsetup.is_null());
    assert!(!c_vert_shader.is_null());
    assert!(!c_frag_shader.is_null());

    assert!(vsetup.is_aligned());
    assert!(c_vert_shader.is_aligned());
    assert!(c_frag_shader.is_aligned());

    let vsetup = unsafe { vsetup.as_mut() }.unwrap();

    let frag_shader = unsafe { CStr::from_ptr(c_frag_shader) }
        .to_string_lossy()
        .to_string();
    let vert_shader = unsafe { CStr::from_ptr(c_vert_shader) }
        .to_string_lossy()
        .to_string();

    let data = unsafe { std::slice::from_raw_parts_mut(data, MAX_FRAMES_IN_FLIGHT as usize) };

    Box::leak(Box::new(VulkanShader::new(
        vert_shader,
        frag_shader,
        vsetup,
        extent,
        format,
        data,
    )))
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_drop(shader: *mut VulkanShader, vsetup: *mut VSetup) {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    assert!(!vsetup.is_null());
    assert!(vsetup.is_aligned());
    let shader = unsafe { shader.as_mut() }.unwrap();
    let vsetup = unsafe { vsetup.as_mut() }.unwrap();

    shader.destroy(vsetup);

    let _ = unsafe { Box::from_raw(shader) };
}

#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_pipeline(shader: *mut VulkanShader) -> vk::Pipeline {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    let shader = unsafe { shader.as_mut() }.unwrap();

    shader.pipeline()
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_desc_set_size(shader: *mut VulkanShader) -> usize {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    let shader = unsafe { shader.as_mut() }.unwrap();

    shader.desc_set_size()
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_desc_get(shader: *mut VulkanShader, idx: i32) -> vk::DescriptorSet {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    let shader = unsafe { shader.as_mut() }.unwrap();

    shader.desc_get(idx as usize)
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_pipeline_layout(shader: *mut VulkanShader) -> vk::PipelineLayout {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    let shader = unsafe { shader.as_mut() }.unwrap();

    return shader.pipeline_layout();
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_render_pass(shader: *mut VulkanShader) -> vk::RenderPass {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());

    let shader = unsafe { shader.as_mut() }.unwrap();

    shader.render_pass()
}
#[unsafe(no_mangle)]
extern "C" fn rs_VulkanShader_reload(
    shader: *mut VulkanShader,
    vsetup: *mut VSetup,
    extent: vk::Extent2D,
    format: vk::Format,
    data: *mut frametexture_data,
) {
    assert!(!shader.is_null());
    assert!(shader.is_aligned());
    assert!(!vsetup.is_null());
    assert!(vsetup.is_aligned());
    let shader = unsafe { shader.as_mut() }.unwrap();
    let vsetup = unsafe { vsetup.as_mut() }.unwrap();
    let data = unsafe { std::slice::from_raw_parts_mut(data, MAX_FRAMES_IN_FLIGHT as usize) };

    shader.reload(vsetup, extent, format, data);
}

/*
std::vector<VkDescriptorSetLayout> mDescLayouts;
VkDescriptorPool mDescPool = nullptr;
std::vector<VkDescriptorSet> mDescSets;

RenderPass *mRenderPass = nullptr;

VkShaderModule mShaderModule = nullptr;

VkShaderModule vertShaderModule = nullptr;
VkShaderModule fragShaderModule = nullptr;
VkPipelineShaderStageCreateInfo mShaderStages[2] = {{}, {}};

VulkanShader();

void pipeline_setup(std::vector<uint32_t> vertBuffer,
                    std::vector<uint32_t> fragBuffer, VkExtent2D extent,
                    VkFormat format);
void desc_setup();
void destroy();
 */
