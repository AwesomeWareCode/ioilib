use std::{
    alloc::{Layout, alloc},
    ptr::null_mut,
};

use vulkanalia::{
    Device,
    vk::{self, DeviceV1_0, InstanceV1_0},
};

use std::os::raw::c_void;
use crate::vulkan::instance_holder::VkInstanceHolder;
 use vulkanalia::vk::Handle;

unsafe extern "C" {
    fn vsetup_get_physical_devices(
        inst: vk::Instance,
        surface: vk::SurfaceKHR,
        devices: *mut *mut c_void,
        out: *mut usize,
    );
    fn vsetup_get_queue_families<'a>(
        surface:  *mut c_void,
        device: *mut vk::PhysicalDevice,
    ) -> QueueFamilies;
}

#[repr(C)]
pub struct QueueFamilies {
    pub graphics_family: i32,
    pub present_family: i32,
    // present_support: vk::Bool32,
}

pub struct VSetup {
    physical_devices: Vec<vk::PhysicalDevice>,
    physical_device_index: usize,
    logical_device: Device,
    graphics_queue: Option<vk::Queue>,
    present_queue: Option<vk::Queue>,
}

impl VSetup {
    pub fn new(inst: &'static mut VkInstanceHolder, surface: vk::SurfaceKHR, idx: usize) -> Self {
        // choose physical device
        let mut physical_device_len = 0;

        unsafe {
            vsetup_get_physical_devices(
                inst.instance.handle(),
                surface,
                null_mut(),
                &mut physical_device_len,
            )
        };
        if physical_device_len == 0 {
            panic!("Failed to find a suitable GPU to render to");
        }

        let mut devices_raw: Vec<*mut c_void> = vec![];
        devices_raw.resize(physical_device_len, null_mut());
        unsafe {
            vsetup_get_physical_devices(
                inst.instance.handle(),
                surface,
                devices_raw.as_mut_ptr(),
                &mut physical_device_len,
            )
        };
        let mut physical_devices = devices_raw.iter().map(|f| vk::PhysicalDevice::from_raw(*f as usize)).collect::<Vec<_>>();

        let mut physical_device_index = idx as isize;
        if physical_devices.len() < idx {
            println!("Invalid index given. Picking GPU based on best qualities.");
            while let None = physical_devices.get(physical_device_index as usize) {
                physical_device_index -= 1;
                if physical_device_index < 0 {
                    panic!("No valid Vulkan devices found.");
                }
            }
        }
        let physical_device_index = physical_device_index as usize;

        // choose logical device
        const QUEUE_PRIORITY: f32 = 1.0;

        let mut queue_create_infos = vec![];

        let families = VSetup::get_queue_families(surface, &mut physical_devices[physical_device_index]);

        if families.graphics_family != -1 {
            queue_create_infos.push(
                vk::DeviceQueueCreateInfoBuilder::default()
                    .queue_family_index(families.graphics_family as u32)
                    .queue_priorities(&[QUEUE_PRIORITY]),
            );
        }
        if families.present_family != -1 {
            if families.graphics_family != -1 {
                if families.graphics_family != families.present_family {
                    queue_create_infos.push(
                        vk::DeviceQueueCreateInfoBuilder::default()
                            .queue_family_index(families.present_family as u32)
                            .queue_priorities(&[QUEUE_PRIORITY]),
                    );
                }
            } else {
                queue_create_infos.push(
                    vk::DeviceQueueCreateInfoBuilder::default()
                        .queue_family_index(families.present_family as u32)
                        .queue_priorities(&[QUEUE_PRIORITY]),
                );
            }
        }

        // No features because we wanna support Vulkan 1.0.
        let features = vk::PhysicalDeviceFeatures {
            sampler_anisotropy: vk::TRUE,
            ..Default::default()
        };

        let wh = vk::KHR_SWAPCHAIN_EXTENSION.name;
        let what = vec![wh.as_ptr()];
        let create_info = vk::DeviceCreateInfoBuilder::default()
            .queue_create_infos(queue_create_infos.as_slice())
            .enabled_extension_names(&what)
            .enabled_features(&features);

        let logical_device = unsafe {
            inst.instance
                .create_device(physical_devices[physical_device_index], &create_info, None)
                .unwrap()
        };

        let graphics_queue = if families.graphics_family != -1 {
            Some(unsafe { logical_device.get_device_queue(families.graphics_family as u32, 0) })
        } else {
            None
        };

        let present_queue = if families.present_family != -1 {
            Some(unsafe { logical_device.get_device_queue(families.present_family as u32, 0) })
        } else {
            None
        };

        Self {
            physical_devices: physical_devices.to_vec(),
            physical_device_index,
            logical_device: logical_device,
            graphics_queue,
            present_queue,
        }
    }

    pub fn physical_device(&self) -> vk::PhysicalDevice {
        self.physical_devices[self.physical_device_index]
    }
    pub fn physical_device_num(&self) -> usize {
        self.physical_devices.len()
    }
    pub fn graphics_queue(&self) -> vk::Queue {
        self.graphics_queue.unwrap()
    }
    pub fn present_queue(&self) -> vk::Queue {
        self.present_queue.unwrap()
    }
    pub fn logical_device(&self) -> &Device {
        &self.logical_device
    }

    pub fn get_queue_families<'a>(
        surface: vk::SurfaceKHR,
        device: &'a mut vk::PhysicalDevice,
    ) -> QueueFamilies {
        println!("passing {:?} to get_queue_families",device);
        let q = unsafe { vsetup_get_queue_families(surface.as_raw() as *mut c_void, device) };

        q
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_new(
    inst: *mut VkInstanceHolder,
    surface: vk::SurfaceKHR,
    idx: usize,
) -> *mut VSetup {
    assert!(!inst.is_null());
    assert!(inst.is_aligned());
    let inst = unsafe { inst.as_mut() }.unwrap();

    Box::leak(Box::new(VSetup::new(inst, surface, idx)))
}

#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_free(setup: *mut VSetup) {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());
    let _ = unsafe { Box::from_raw(setup.as_mut().unwrap()) };
}
#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_physical_device(setup: *mut VSetup) -> vk::PhysicalDevice {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let setup = unsafe { setup.as_mut() }.unwrap();
    return setup.physical_device();
}
#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_physical_device_num(setup: *mut VSetup) -> usize {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let setup = unsafe { setup.as_mut() }.unwrap();
    return setup.physical_device_num();
}

#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_graphics_queue(setup: *mut VSetup) -> vk::Queue {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let setup = unsafe { setup.as_mut() }.unwrap();
    return setup.graphics_queue();
}

#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_present_queue(setup: *mut VSetup) -> vk::Queue {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let setup = unsafe { setup.as_mut() }.unwrap();
    return setup.present_queue();
}
#[unsafe(no_mangle)]
pub extern "C" fn rs_vsetup_logical_device(setup: *mut VSetup) -> vk::Device {
    assert!(!setup.is_null());
    assert!(setup.is_aligned());

    let setup = unsafe { setup.as_mut() }.unwrap();
    return setup.logical_device().handle();
}
