use std::collections::LinkedList;

use vulkanalia::vk::{
    self, AccessFlags, BufferMemoryBarrier, CommandBufferLevel, DependencyFlags, DeviceV1_0,
    HasBuilder, ImageAspectFlags, MemoryBarrier, PipelineStageFlags,
};

use crate::setup::VSetup;

pub struct CommandPool {
    pool: vk::CommandPool,
    buffer: Vec<vk::CommandBuffer>,
    // index: usize,
    framebuffers: LinkedList<vk::Framebuffer>,
}

impl CommandPool {
    fn new(setup: &mut VSetup, surface: vk::SurfaceKHR) -> Self {
        let device = setup.physical_device();
        let logical_device = setup.logical_device();

        let families = VSetup::get_queue_families(surface, device);

        let family = {
            if families.graphics_family != -1 {
                families.graphics_family as u32
            } else {
                families.present_family as u32
            }
        };

        let pool_info = vk::CommandPoolCreateInfo::builder()
            .flags(vk::CommandPoolCreateFlags::RESET_COMMAND_BUFFER)
            .queue_family_index(family);

        let pool = unsafe { logical_device.create_command_pool(&pool_info, None) }.unwrap();

        let alloc_info = vk::CommandBufferAllocateInfo::builder()
            .command_pool(pool)
            .level(CommandBufferLevel::PRIMARY)
            .command_buffer_count(1);

        let buffer = unsafe { logical_device.allocate_command_buffers(&alloc_info) }.unwrap();

        Self {
            pool,
            buffer,
            // index: 0,
            framebuffers: LinkedList::new(),
        }
    }
    fn destroy(&self, setup: &mut VSetup) {
        let device = setup.logical_device();

        unsafe {
            device.free_command_buffers(self.pool, &self.buffer);
            device.destroy_command_pool(self.pool, None);
        };
    }
    fn transition_image(
        &self,
        setup: &mut VSetup,
        img: vk::Image,
        old_layout: vk::ImageLayout,
        new_layout: vk::ImageLayout,
    ) {
        let barrier = vk::ImageMemoryBarrier::builder()
            .src_access_mask(AccessFlags::empty())
            .dst_access_mask(AccessFlags::empty())
            .old_layout(old_layout)
            .new_layout(new_layout)
            .src_queue_family_index(vk::QUEUE_FAMILY_IGNORED)
            .dst_queue_family_index(vk::QUEUE_FAMILY_IGNORED)
            .image(img)
            .subresource_range(
                vk::ImageSubresourceRange::builder()
                    .aspect_mask(ImageAspectFlags::COLOR)
                    .base_mip_level(0)
                    .level_count(1)
                    .base_array_layer(0)
                    .layer_count(1),
            );

        unsafe {
            setup.logical_device().cmd_pipeline_barrier(
                self.buffer[0],
                PipelineStageFlags::TRANSFER,
                PipelineStageFlags::TRANSFER,
                DependencyFlags::empty(),
                &[] as &[MemoryBarrier],
                &[] as &[BufferMemoryBarrier],
                &[barrier],
            )
        };
    }

    fn push_framebuffer(&mut self, fb: vk::Framebuffer) {
        self.framebuffers.push_back(fb);
    }

    fn clear_framebuffers(&mut self, setup: &mut VSetup) {
        let device = setup.logical_device();
        for framebuffer in &mut self.framebuffers {
            unsafe {
                device.destroy_framebuffer(*framebuffer, None);
            }
        }
        self.framebuffers = LinkedList::new();

        /*
        for (auto framebuffer : command_pool()->framebuffers) {
          vkDestroyFramebuffer(mSetup->logical_device(), framebuffer, nullptr);
        }
        command_pool()->framebuffers.erase(command_pool()->framebuffers.begin(),
                                           command_pool()->framebuffers.end());*/
    }
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_create(
    setup: *mut VSetup,
    surface: vk::SurfaceKHR,
) -> *mut CommandPool {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());
    let setup = unsafe { setup.as_mut() }.unwrap();

    Box::leak(Box::new(CommandPool::new(setup, surface))) as *mut CommandPool
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_drop(cmd_pool: *mut CommandPool, setup: *mut VSetup) {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let cmd_pool = unsafe { cmd_pool.as_mut() }.unwrap();
    let setup = unsafe { setup.as_mut() }.unwrap();

    cmd_pool.destroy(setup);

    let _ = unsafe { Box::from_raw(cmd_pool) };
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_buffer(cmd_pool: *mut CommandPool) -> vk::CommandBuffer {
    assert!(!cmd_pool.is_null());
    assert!(cmd_pool.is_aligned());

    let cmd_pool = unsafe { cmd_pool.as_mut() }.unwrap();

    cmd_pool.buffer[0]
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_transition_image(
    cmd_pool: *mut CommandPool,
    setup: *mut VSetup,
    img: vk::Image,
    old_layout: i32,
    new_layout: i32,
) {
    assert!(!cmd_pool.is_null());
    assert!(cmd_pool.is_aligned());

    assert!(!setup.is_null());
    assert!(setup.is_aligned());
    let setup = unsafe { setup.as_mut() }.unwrap();

    let cmd_pool = unsafe { cmd_pool.as_mut() }.unwrap();

    // println!("{} {}", old_layout, new_layout);
    cmd_pool.transition_image(
        setup,
        img,
        vk::ImageLayout::from_raw(old_layout),
        vk::ImageLayout::from_raw(new_layout),
    );
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_push_framebuffer(cmd_pool: *mut CommandPool, fb: vk::Framebuffer) {
    assert!(!cmd_pool.is_null());
    assert!(cmd_pool.is_aligned());
    let cmd_pool = unsafe { cmd_pool.as_mut() }.unwrap();

    cmd_pool.push_framebuffer(fb);
}

#[unsafe(no_mangle)]
extern "C" fn rs_CommandPool_clear_framebuffers(cmd_pool: *mut CommandPool, setup: *mut VSetup) {
    assert!(!cmd_pool.is_null());
    assert!(cmd_pool.is_aligned());

    let cmd_pool = unsafe { cmd_pool.as_mut() }.unwrap();

    assert!(!setup.is_null());
    assert!(setup.is_aligned());
    let setup = unsafe { setup.as_mut() }.unwrap();

    cmd_pool.clear_framebuffers(setup);
}
