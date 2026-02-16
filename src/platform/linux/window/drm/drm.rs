use std::{
    ffi::CStr,
    os::{
        fd::AsRawFd,
        raw::{c_char, c_int},
    },
    sync::Arc,
};

use drm::Device;
use drm::control::{Device as ControlDevice, connector::State};

use gbm::{BufferObjectFlags, Device as GBMDevice, Surface};
use hashbrown::HashMap;

#[derive(Debug)]
struct Card(std::fs::File);

impl std::os::unix::io::AsFd for Card {
    fn as_fd(&self) -> std::os::unix::prelude::BorrowedFd<'_> {
        self.0.as_fd()
    }
}

impl Device for Card {}
impl ControlDevice for Card {}

impl Card {
    pub fn open(path: &str) -> std::io::Result<Self> {
        let mut options = std::fs::OpenOptions::new();
        options.read(true);
        options.write(true);
        Ok(Card(options.open(path)?))
    }

    pub fn open_by_path(card: String) -> Self {
        let path = &format!("/dev/dri/by-path/pci-{}-card", card);
        println!("{}", path);
        return Self::open(path.as_str()).unwrap();
    }
}

#[repr(C)]
struct DRMWindowDispatchTable {
    prepare: unsafe extern "C" fn(drm: *mut DRMWindow),
    wait_vblank: unsafe extern "C" fn(drm: *mut DRMWindow),
    set_crtc: unsafe extern "C" fn(drm: *mut DRMWindow),
    drm_fd: unsafe extern "C" fn(drm: *mut DRMWindow) -> i32,
    connector_id: unsafe extern "C" fn(drm: *mut DRMWindow) -> u32,
    plane_index: unsafe extern "C" fn(drm: *mut DRMWindow) -> u32,
    width: unsafe extern "C" fn(drm: *mut DRMWindow) -> u32,
    height: unsafe extern "C" fn(drm: *mut DRMWindow) -> u32,
    should_close: unsafe extern "C" fn(drm: *mut DRMWindow) -> bool,
    is_fullscreen: unsafe extern "C" fn(drm: *mut DRMWindow) -> bool,
    toggle_fullscreen: unsafe extern "C" fn(drm: *mut DRMWindow),
    get_mouse_position: unsafe extern "C" fn(drm: *mut DRMWindow, x: *mut f32, y: *mut f32),
    get_mouse_delta: unsafe extern "C" fn(drm: *mut DRMWindow, x: *mut f32, y: *mut f32),
    get_mouse_wheel_move: unsafe extern "C" fn(drm: *mut DRMWindow, x: *mut f32, y: *mut f32),
}

// struct InputInterface;

// impl LibinputInterface for InputInterface {
//     fn open_restricted(
//         &mut self,
//         path: &std::path::Path,
//         flags: i32,
//     ) -> Result<std::os::unix::prelude::OwnedFd, i32> {
//         OpenOptions::new()
//             .custom_flags(flags)
//             .read((flags & O_RDONLY != 0) | (flags & O_RDWR != 0))
//             .write((flags & O_WRONLY != 0) | (flags & O_RDWR != 0))
//             .open(path)
//             .map(|file| file.into())
//             .map_err(|err| err.raw_os_error().unwrap())
//     }

//     fn close_restricted(&mut self, fd: std::os::unix::prelude::OwnedFd) {
//         let _ = File::from(fd);
//     }
// }

struct DRMWindow {
    width: u32,
    height: u32,
    card: Arc<Card>,
    gbm_device: GBMDevice<Arc<Card>>,
    gbm_surface: Surface<Card>,

    connector: drm::control::connector::Info,
    crtc: drm::control::crtc::Handle,

    plane: drm::control::plane::Handle,

    framebuffers: HashMap<u64, drm::control::framebuffer::Handle>,
}

impl DRMWindow {
    fn new(card: String, _width: i32, _height: i32) -> Self {
        let card = Arc::new(Card::open_by_path(card));

        let handles = card.resource_handles().unwrap();

        // Get the first connector that's connected
        let connector = handles
            .connectors()
            .iter()
            .map(|f| card.get_connector(*f, true))
            .filter(|f| f.is_ok())
            .map(|f| f.unwrap())
            .filter(|f| f.state() == State::Connected)
            .collect::<Vec<_>>()
            .first()
            .unwrap()
            .clone();

        let crtc = *handles.crtcs.first().unwrap();

        let mode = connector.modes().first().unwrap();

        let plane = **card
            .clone()
            .plane_handles()
            .unwrap()
            .iter()
            .filter(|plane_handle| {
                let plane = card.get_plane(**plane_handle).unwrap();

                let compatible_crtcs = handles.filter_crtcs(plane.possible_crtcs());

                let properties = card.get_properties(**plane_handle).unwrap();
                for (&id, &value) in properties.iter() {
                    let Ok(info) = card.get_property(id) else {
                        continue;
                    };

                    if info
                        .name()
                        .to_str()
                        .map(|name| name == "type")
                        .unwrap_or(false)
                    {
                        return true;
                    }
                }
                false
            })
            .collect::<Vec<_>>()
            .first()
            .unwrap();

        let width = mode.size().0 as u32;
        let height = mode.size().1 as u32;

        let gbm_device = GBMDevice::new(card.clone()).unwrap();

        let gbm_surface = gbm_device
            .create_surface(
                width as u32,
                height,
                gbm::Format::Xrgb8888,
                BufferObjectFlags::SCANOUT | BufferObjectFlags::RENDERING,
            )
            .unwrap();

        // let mut input = Libinput::new_with_udev(InputInterface);
        // input.udev_assign_seat("seat0").unwrap();

        // let xkb_keymap = Keymap::new_from_names(
        //     Context::new(ContextFlags::NO_FLAGS).unwrap(),
        //     None,
        //     CompileFlags::NO_FLAGS,
        // )
        // .unwrap();
        // let xkb_state = xkbcommon_rs::State::new(xkb_keymap.clone());

        Self {
            width,
            height,
            card,
            gbm_surface,
            gbm_device,
            connector,
            crtc,
            framebuffers: HashMap::new(),
            plane,
        }
    }

    unsafe extern "C" fn prepare(_s: *mut Self) {}
    unsafe extern "C" fn wait_vblank(s: *mut Self) {
        (*s).gbm_device
            .wait_vblank(
                drm::VblankWaitTarget::Relative(1),
                drm::VblankWaitFlags::empty(),
                0,
                0,
            )
            .unwrap();
    }
    unsafe extern "C" fn set_crtc(s: *mut Self) {
        let mode = (*s).connector.modes().first().unwrap();

        unsafe {
            let front_buffer = (*s).gbm_surface.lock_front_buffer().unwrap();
            let handle = front_buffer.handle();

            // if let Some(fence) = &(*s).prev_fence {
            //     fence.destroy((*s));
            //     (*s).prev_fence = None;
            // }

            if !(*s).framebuffers.contains_key(&handle.u64_) {
                (*s).framebuffers.insert(
                    handle.u64_,
                    (*s).card.add_framebuffer(&front_buffer, 24, 32).unwrap(),
                );
            }

            (*s).card
                .set_crtc(
                    (*s).crtc,
                    (*s).framebuffers.get(&handle.u64_).copied(),
                    (0, 0),
                    &[(*s).connector.handle()],
                    Some(*mode),
                )
                .unwrap();
        }
    }
    unsafe extern "C" fn drm_fd(s: *mut Self) -> i32 {
        let fd = unsafe { s.as_mut().unwrap_unchecked() }
            .gbm_device
            .0
            .as_raw_fd();
        println!("returning {}", fd);
        return fd;
    }
    unsafe extern "C" fn connector_id(s: *mut Self) -> u32 {
        return (*s).connector.interface_id();
    }
    unsafe extern "C" fn plane_index(s: *mut Self) -> u32 {
        return (*s).plane.into();
    }
    unsafe extern "C" fn width(s: *mut Self) -> u32 {
        return (*s).width;
    }
    unsafe extern "C" fn height(s: *mut Self) -> u32 {
        return (*s).height;
    }
    unsafe extern "C" fn should_close(_s: *mut Self) -> bool {
        return false;
    }
    unsafe extern "C" fn is_fullscreen(_s: *mut Self) -> bool {
        return true;
    }
    unsafe extern "C" fn toggle_fullscreen(_s: *mut Self) {}
    unsafe extern "C" fn get_mouse_position(_s: *mut Self, x: *mut f32, y: *mut f32) {
        *x = 0.0;
        *y = 0.0;
    }
    unsafe extern "C" fn get_mouse_delta(_s: *mut Self, x: *mut f32, y: *mut f32) {
        *x = 0.0;
        *y = 0.0;
    }
    unsafe extern "C" fn get_mouse_wheel_move(_s: *mut Self, x: *mut f32, y: *mut f32) {
        *x = 0.0;
        *y = 0.0;
    }
}

#[unsafe(no_mangle)]
extern "C" fn new_drm_window(title: *const c_char, width: c_int, height: c_int) -> *mut DRMWindow {
    let title = unsafe { CStr::from_ptr(title) };
    return Box::leak(Box::new(DRMWindow::new(
        title.to_string_lossy().to_string(),
        width,
        height,
    ))) as *mut _;
}
#[unsafe(no_mangle)]
extern "C" fn drop_drm_window(ptr: *mut DRMWindow) {
    let _ = unsafe { Box::from_raw(ptr) };
}

#[unsafe(no_mangle)]
extern "C" fn drm_window_dp_table() -> DRMWindowDispatchTable {
    return DRMWindowDispatchTable {
        prepare: DRMWindow::prepare,
        wait_vblank: DRMWindow::wait_vblank,
        set_crtc: DRMWindow::set_crtc,
        drm_fd: DRMWindow::drm_fd,
        connector_id: DRMWindow::connector_id,
        plane_index: DRMWindow::plane_index,
        width: DRMWindow::width,
        height: DRMWindow::height,
        should_close: DRMWindow::should_close,
        is_fullscreen: DRMWindow::is_fullscreen,
        toggle_fullscreen: DRMWindow::toggle_fullscreen,
        get_mouse_position: DRMWindow::get_mouse_position,
        get_mouse_delta: DRMWindow::get_mouse_delta,
        get_mouse_wheel_move: DRMWindow::get_mouse_wheel_move,
    };
}
