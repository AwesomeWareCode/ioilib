use std::{collections::HashSet, ffi::CStr, os::raw::c_void};

use vulkanalia::loader::LibloadingLoader;
use vulkanalia::vk::HasBuilder;
use vulkanalia::{
    Entry, Instance,
    vk::{self, EntryV1_0, ExtDebugUtilsExtensionInstanceCommands, Handle, InstanceV1_0},
};

pub struct VkInstanceHolder {
    pub instance: Instance,
    pub entry: Entry,
    pub debug_messenger: Option<vk::DebugUtilsMessengerEXT>,
    pub debug: bool,
}

#[unsafe(no_mangle)]
pub extern "C" fn new_instance_holder(
    allocator: *mut vk::AllocationCallbacks,
    debug: bool,
) -> *mut VkInstanceHolder {
    let allocator = unsafe { allocator.as_ref() };

    #[cfg(not(target_os = "windows"))]
    let loader = unsafe { LibloadingLoader::new("libvulkan.so").unwrap() };
    #[cfg(target_os = "windows")]
    let loader = unsafe { LibloadingLoader::new("vulkan-1.dll").unwrap() };

    let entry = unsafe { Entry::new(loader).unwrap() };

    #[cfg(debug_assertions)]
    let available_extensions = unsafe { entry.enumerate_instance_extension_properties(None) }
        .unwrap()
        .iter()
        .map(|l| l.extension_name)
        .collect::<HashSet<_>>();

    let available_layers = unsafe { entry.enumerate_instance_layer_properties() }
        .unwrap()
        .iter()
        .map(|l| l.layer_name)
        .collect::<HashSet<_>>();

    let surface_ext = vk::KHR_SURFACE_EXTENSION.name;
    #[cfg(target_os = "windows")]
    let win32_ext = vk::KHR_WIN32_SURFACE_EXTENSION.name;
    #[cfg(target_os = "linux")]
    let xcb_ext = vk::KHR_XCB_SURFACE_EXTENSION.name;
    #[cfg(target_os = "linux")]
    let wayland_ext = vk::KHR_WAYLAND_SURFACE_EXTENSION.name;
    #[cfg(target_os = "linux")]
    let drm_disp_ext = vk::EXT_ACQUIRE_DRM_DISPLAY_EXTENSION.name;

    let mut enabled_extension_names = vec![
        surface_ext.as_ptr(),
        #[cfg(target_os = "windows")]
        win32_ext.as_ptr(),
        #[cfg(not(debug_assertions))]
        #[cfg(target_os = "linux")]
        wayland_ext.as_ptr(),
        #[cfg(not(debug_assertions))]
        #[cfg(target_os = "linux")]
        drm_disp_ext.as_ptr(),
    ];

    #[cfg(debug_assertions)]
    #[cfg(target_os = "linux")]
    {
        if available_extensions.contains(&xcb_ext) {
            enabled_extension_names.push(xcb_ext.as_ptr());
        }
        if available_extensions.contains(&wayland_ext) {
            enabled_extension_names.push(wayland_ext.as_ptr());
        }
    }
    let mut enabled_layer_names = vec![];
    if debug {
        enabled_extension_names.push(vk::EXT_DEBUG_UTILS_EXTENSION.name.as_ptr());

        const VALIDATION_LAYER: vk::ExtensionName =
            vk::ExtensionName::from_bytes(b"VK_LAYER_KHRONOS_validation");

        if available_layers.contains(&VALIDATION_LAYER) {
            enabled_layer_names.push(VALIDATION_LAYER.as_ptr());
        } else {
            println!(
                "WARNING: Validation layers requested but VK_LAYER_KHRONOS_validation not in avaliable extensions."
            );
        }
    }

    let application_info = vk::ApplicationInfo::builder()
        .application_name(b"ioilib application (vulkan)\0")
        .application_version(vk::make_version(1, 1, 0))
        .engine_name(b"No Engine\0")
        .engine_version(vk::make_version(1, 0, 0))
        .api_version(vk::make_version(1, 1, 0));
    let instance = unsafe {
        entry.create_instance(
            &vk::InstanceCreateInfo::builder()
                .enabled_extension_names(enabled_extension_names.as_slice())
                .enabled_layer_names(enabled_layer_names.as_slice())
                .application_info(&application_info),
            allocator,
        )
    }
    .unwrap();

    let debug_messenger = if debug {
        let debug_info = vk::DebugUtilsMessengerCreateInfoEXT::builder()
            .message_type(
                vk::DebugUtilsMessageTypeFlagsEXT::GENERAL
                    | vk::DebugUtilsMessageTypeFlagsEXT::VALIDATION
                    | vk::DebugUtilsMessageTypeFlagsEXT::PERFORMANCE,
            )
            .message_severity(
                vk::DebugUtilsMessageSeverityFlagsEXT::ERROR
                    | vk::DebugUtilsMessageSeverityFlagsEXT::WARNING,
            )
            .user_callback(Some(debug_callback));

        Some(unsafe { instance.create_debug_utils_messenger_ext(&debug_info, allocator) }.unwrap())
    } else {
        None
    };

    Box::leak(Box::new(VkInstanceHolder {
        instance,
        entry,
        debug_messenger,
        debug,
    }))
}

#[unsafe(no_mangle)]
pub extern "C" fn instance_holder_get_instance(holder: *mut VkInstanceHolder) -> vk::Instance {
    assert!(holder.is_aligned());
    assert!(!holder.is_null());
    let handle = unsafe { holder.as_mut().unwrap() }.instance.handle();
    assert!(!handle.is_null());
    handle
}

extern "system" fn debug_callback(
    severity: vk::DebugUtilsMessageSeverityFlagsEXT,
    type_: vk::DebugUtilsMessageTypeFlagsEXT,
    data: *const vk::DebugUtilsMessengerCallbackDataEXT,
    _: *mut c_void,
) -> vk::Bool32 {
    let data = unsafe { *data };
    let message = unsafe { CStr::from_ptr(data.message) }.to_string_lossy();

    if severity >= vk::DebugUtilsMessageSeverityFlagsEXT::ERROR {
        println!("[ERROR] ({:?}) {}", type_, message);
    } else if severity >= vk::DebugUtilsMessageSeverityFlagsEXT::WARNING {
        println!("[WARNING] ({:?}) {}", type_, message);
    } else if severity >= vk::DebugUtilsMessageSeverityFlagsEXT::INFO {
        println!("[DEBUG] ({:?}) {}", type_, message);
    } else {
        println!("[TRACE] ({:?}) {}", type_, message);
    }

    vk::FALSE
}
