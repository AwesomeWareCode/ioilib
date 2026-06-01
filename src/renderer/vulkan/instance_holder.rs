use std::ptr::null_mut;
use std::{collections::HashSet, ffi::CStr, os::raw::c_void};

#[cfg(target_os = "macos")]
use vulkanalia::Version;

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

#[cfg(target_os = "macos")]
const PORTABILITY_MACOS_VERSION: Version = Version::new(1, 3, 216);

#[unsafe(no_mangle)]
pub extern "C" fn new_instance_holder(
    allocator: *mut vk::AllocationCallbacks,
    debug: bool,
) -> *mut VkInstanceHolder {
    let allocator = unsafe { allocator.as_ref() };

    #[cfg(target_os = "windows")]
    let loader = unsafe { LibloadingLoader::new("vulkan-1.dll") };
    #[cfg(target_os = "macos")]
    let loader = unsafe { LibloadingLoader::new("libvulkan.dylib") };
    #[cfg(not(target_os = "windows"))]
    #[cfg(not(target_os = "macos"))]
    let mut loader = unsafe { LibloadingLoader::new("libvulkan.so") };
    // some linux distros have it as libvulkan.so.1
    #[cfg(not(target_os = "windows"))]
    #[cfg(not(target_os = "macos"))]
    if let Err(err) = loader {
        println!(
            "Error loading libvulkan.so! {:?}. Trying libvulkan.so.1",
            err
        );
        loader = unsafe { LibloadingLoader::new("libvulkan.so.1") };
    }

    let loader = match loader {
        Ok(a) => a,
        Err(err) => {
            println!("Error loading Vulkan! {:?}. Returning null.", err);
            return null_mut();
        }
    };

    println!("vulkan lib found");

    let entry = unsafe { Entry::new(loader).unwrap() };

    /* see comment below for why this is under debug. */
    #[cfg(debug_assertions)]
    #[cfg(target_os = "linux")]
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
    let drm_acquire_disp_ext = vk::EXT_ACQUIRE_DRM_DISPLAY_EXTENSION.name;
    #[cfg(target_os = "linux")]
    let drm_direct_disp_ext = vk::EXT_DIRECT_MODE_DISPLAY_EXTENSION.name;
    #[cfg(target_os = "linux")]
    let drm_disp_ext = vk::KHR_DISPLAY_EXTENSION.name;

    #[cfg(target_os = "macos")]
    let metal_surface_ext = vk::EXT_METAL_SURFACE_EXTENSION.name;

    let mut enabled_extension_names = vec![
        surface_ext.as_ptr(),
        #[cfg(target_os = "windows")]
        win32_ext.as_ptr(),
        /*
         * So this is weird, uh... certain programs like RenderDoc don't like it when we try to ask for the Wayland KHR because it doesn't support it. So we should just check if the extensions are avaliable, right? But as you saw above, we call the function for even checking avaliable extensions under debug builds only. By calling that function at all, it fucks up Mangohud (an important enough program in Linux gaming that we want to support it) into thinking we are an OpenGL program, resulting in it trying to get an EGL pointer and crashing. Honestly wonder if I should go to their repo and report this, but I'm lazy so it's not that big of a loss to just do this instead. ~ioi_xd
         */
        #[cfg(not(debug_assertions))]
        #[cfg(target_os = "linux")]
        wayland_ext.as_ptr(),
        #[cfg(not(debug_assertions))]
        #[cfg(target_os = "linux")]
        drm_acquire_disp_ext.as_ptr(),
        #[cfg(target_os = "linux")]
        drm_direct_disp_ext.as_ptr(),
        #[cfg(target_os = "linux")]
        drm_disp_ext.as_ptr(),
        #[cfg(target_os = "macos")]
        metal_surface_ext.as_ptr(),
    ];

    let flags = {
        #[cfg(target_os = "macos")]
        if entry.version().unwrap() >= PORTABILITY_MACOS_VERSION {
            enabled_extension_names.push(
                vk::KHR_GET_PHYSICAL_DEVICE_PROPERTIES2_EXTENSION
                    .name
                    .as_ptr(),
            );
            enabled_extension_names.push(vk::KHR_PORTABILITY_ENUMERATION_EXTENSION.name.as_ptr());
            vk::InstanceCreateFlags::ENUMERATE_PORTABILITY_KHR
        } else {
            vk::InstanceCreateFlags::empty()
        }

        #[cfg(not(target_os = "macos"))]
        vk::InstanceCreateFlags::empty()
    };

    let mut enabled_layer_names = vec![];
    #[cfg(debug_assertions)]
    if debug {
        #[cfg(target_os = "linux")]
        if available_extensions.contains(&xcb_ext) {
            enabled_extension_names.push(xcb_ext.as_ptr());
        }
        #[cfg(target_os = "linux")]
        if available_extensions.contains(&wayland_ext) {
            enabled_extension_names.push(wayland_ext.as_ptr());
        }
        #[cfg(target_os = "linux")]
        if available_extensions.contains(&drm_acquire_disp_ext) {
            enabled_extension_names.push(drm_acquire_disp_ext.as_ptr());
        }
        #[cfg(target_os = "linux")]
        if available_extensions.contains(&drm_direct_disp_ext) {
            enabled_extension_names.push(drm_direct_disp_ext.as_ptr());
        }
        #[cfg(target_os = "linux")]
        if available_extensions.contains(&drm_disp_ext) {
            enabled_extension_names.push(drm_disp_ext.as_ptr());
        }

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
    match unsafe {
        entry.create_instance(
            &vk::InstanceCreateInfo::builder()
                .enabled_extension_names(enabled_extension_names.as_slice())
                .enabled_layer_names(enabled_layer_names.as_slice())
                .flags(flags)
                .application_info(&application_info),
            allocator,
        )
    } {
        Ok(instance) => {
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

                Some(
                    unsafe { instance.create_debug_utils_messenger_ext(&debug_info, allocator) }
                        .unwrap(),
                )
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
        Err(err) => {
            println!("Error initializing vulkan: {:?}", err);
            return null_mut();
        }
    }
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
