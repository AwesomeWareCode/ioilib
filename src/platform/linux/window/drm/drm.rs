use std::{
    ffi::{CStr, c_void},
    fs::{File, OpenOptions},
    os::{
        fd::AsRawFd,
        raw::{c_char, c_int},
        unix::fs::OpenOptionsExt,
    },
    sync::Arc,
};

use drm::control::{
    self, AtomicCommitFlags, Device as ControlDevice, atomic::AtomicModeReq, connector::State,
};
use drm::{Device, control::PageFlipFlags};

use gbm::{BufferObjectFlags, Device as GBMDevice, Surface};
use hashbrown::HashMap;

// use input::event::{
//     KeyboardEvent,
//     pointer::{Axis, PointerScrollEvent},
// };
// use input::ffi::{libinput_event_keyboard_get_key, libinput_event_keyboard_get_key_state};
// use input::{AsRaw, Libinput, LibinputInterface};
use libc::{O_RDONLY, O_RDWR, O_WRONLY};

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
    finish: unsafe extern "C" fn(drm: *mut DRMWindow),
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

struct DRMWindow {
    width: u32,
    height: u32,
    mouse_x: f32,
    mouse_y: f32,
    card: Arc<Card>,
    gbm_device: GBMDevice<Arc<Card>>,
    gbm_surface: Surface<Card>,
    connector: drm::control::connector::Info,
    crtc: drm::control::crtc::Handle,
    plane: drm::control::plane::Handle,
    framebuffers: HashMap<u64, drm::control::framebuffer::Handle>,
    // input: Libinput,
    window: *mut c_void,
}

impl DRMWindow {
    fn new(card: String, window: *mut c_void) -> Self {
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
            // input,
            window,
            mouse_x: 0.0,
            mouse_y: 0.0,
        }
    }

    unsafe extern "C" fn prepare(s: *mut Self) {
        // (*s).input.dispatch().unwrap();
        // for ev in &mut (*s).input {
        //     match ev {
        //         input::Event::Keyboard(keyboard_event) => match keyboard_event {
        //             KeyboardEvent::Key(keyboard_key_event) => {
        //                 let key = unsafe {
        //                     libinput_event_keyboard_get_key(keyboard_key_event.as_raw() as *mut _)
        //                 } + 8;
        //                 let state = unsafe {
        //                     libinput_event_keyboard_get_key_state(
        //                         keyboard_key_event.as_raw() as *mut _
        //                     )
        //                 };
        //                 drm_libinput_key_to_cpp((*s).window, key, state);
        //             }
        //             _ => {}
        //         },
        //         input::Event::Pointer(pointer_event) => match pointer_event {
        //             input::event::PointerEvent::Motion(event) => {}
        //             input::event::PointerEvent::MotionAbsolute(event) => {
        //                 (*s).mouse_x = event.absolute_x() as f32;
        //                 (*s).mouse_y = event.absolute_y() as f32;
        //             }
        //             input::event::PointerEvent::Button(event) => {
        //                 drm_libinput_mouse_click_to_cpp(
        //                     (*s).window,
        //                     event.button() as u32,
        //                     event.button_state() as u32,
        //                 );
        //             }
        //             input::event::PointerEvent::ScrollWheel(event) => {
        //                 event.scroll_value(Axis::Vertical);
        //             }
        //             input::event::PointerEvent::ScrollFinger(event) => {
        //                 event.scroll_value(Axis::Vertical);
        //             }
        //             input::event::PointerEvent::ScrollContinuous(event) => {
        //                 event.scroll_value(Axis::Vertical);
        //             }
        //             _ => {}
        //         },
        //         _ => {}
        //     }
        // }
    }
    unsafe extern "C" fn finish(s: *mut Self) {
        (*s).gbm_device
            .wait_vblank(
                drm::VblankWaitTarget::Absolute(1),
                drm::VblankWaitFlags::empty(),
                0,
                0,
            )
            .unwrap();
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
    unsafe extern "C" fn get_mouse_position(s: *mut Self, x: *mut f32, y: *mut f32) {
        *x = (*s).mouse_x;
        *y = (*s).mouse_y;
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
extern "C" fn new_drm_window(title: *const c_char, window: *mut c_void) -> *mut DRMWindow {
    let title = unsafe { CStr::from_ptr(title) };
    return Box::leak(Box::new(DRMWindow::new(
        title.to_string_lossy().to_string(),
        window,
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
        finish: DRMWindow::finish,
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

unsafe extern "C" {
    fn drm_libinput_key_to_cpp(window: *mut c_void, key: u32, state: u32);
    fn drm_libinput_mouse_click_to_cpp(window: *mut c_void, button: u32, state: u32);
}
