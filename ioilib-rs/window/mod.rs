use std::{ffi::CString, os::raw::c_char, str::FromStr};

use crate::{
    gamepad::{Gamepad, il_gamepad},
    gen_wrapper,
    renderer::{Renderer, il_renderer},
    types::{Image, KeyboardKey, MouseButton, MouseCursor, Vec2, il_image, il_vec2},
};

bitfield::bitfield! {
#[derive(Clone, Copy)]
#[repr(C)]
pub struct WindowFlags(u16);
/// try enabling V-Sync on GPU
vsync_hint, set_vsync_hint: 0;
/// run program in fullscreen
fullscreen_mode, set_fullscreen_mode: 1;
/// allow resizable window
window_resizable, set_window_resizable: 2;
/// disable window decoration (frame and buttons)
window_undecorated, set_window_undecorated: 3;
/// hide window
window_hidden, set_window_hidden: 4;
/// minimize window (iconify)
window_minimized, set_window_minimized: 5;
/// maximize window (expanded to monitor)
window_maximized, set_window_maximized: 6;
/// window non focused
window_unfocused, set_window_unfocused: 7;
/// window always on top
window_topmost, set_window_topmost: 8;
/// allow the framebuffer's alpha channel to show what's behind the window
/// (the compositor treats the output as premultiplied alpha)
window_transparent, set_window_transparent: 9;
}

gen_wrapper!(
    il_gpu_info,
    GPUInfo,
    "Information about a GPU in the system"
);

gen_wrapper!(il_window, Window, "Window");

impl GPUInfo {
    pub fn idx(&self) -> usize {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gpu_info_get_idx(inner: il_gpu_info) -> usize;
        }
        unsafe { il_gpu_info_get_idx(self.0) }
    }
    pub fn name(&self) -> String {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gpu_info_get_name(inner: il_gpu_info, name: *mut [u8; 255]);
        }
        let mut buf = [0; 255];
        unsafe { il_gpu_info_get_name(self.0, &mut buf) };
        return String::from_utf8(buf.to_vec()).unwrap().replace("\0", "");
    }
}

#[repr(C)]
#[derive(PartialEq, Eq, PartialOrd, Ord)]
pub enum WindowBackend {
    Unknown = 0,
    X11 = 1,
    Wayland = 2,
    Win32 = 3,
    KMSDRM = 4,
    Cocoa = 5,
}

#[repr(C)]
#[derive(PartialEq, Eq, PartialOrd, Ord)]
pub enum RendererType {
    Auto = 0,
    Vulkan = 1,
    OpenGL = 2,
}

impl Window {
    /// Grab the renderer that the Window will use, using the nth gpu.
    pub fn get_renderer(&self, n: usize, ty: RendererType) -> Renderer {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_renderer(v: il_window, n: usize, ty: RendererType) -> il_renderer;
        }
        Renderer(unsafe { il_window_get_renderer(self.0, n, ty) })
    }
    /// Prepare the window for the following code. Called at the beginning of the
    /// game loop.
    pub fn prepare(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_prepare(v: il_window);
        }
        unsafe {
            il_window_prepare(self.0);
        }
    }
    /// Consider the window finished with any tasks. Called at the end of the game
    /// loop.
    pub fn finish(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_finish(v: il_window);
        }
        unsafe {
            il_window_finish(self.0);
        }
    }
    /// Get the position of the window
    pub fn position(&self) -> Vec2 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_position(v: il_window) -> il_vec2;
        }
        Vec2(unsafe { il_window_position(self.0) })
    }
    /// Set the position of the window
    pub fn set_position(&self, v: Vec2) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_position(v: il_window, v: il_vec2);
        }
        unsafe {
            il_window_set_position(self.0, v.0);
        }
    }
    /// Get the width of the window
    pub fn width(&self) -> i32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_width(v: il_window) -> i32;
        }
        unsafe { il_window_width(self.0) }
    }
    /// Get the height of the window
    pub fn height(&self) -> i32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_height(v: il_window) -> i32;
        }
        unsafe { il_window_height(self.0) }
    }
    /// Get the Window's flags
    pub fn flags(&self) -> WindowFlags {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_flags(v: il_window) -> WindowFlags;
        }
        unsafe { il_window_flags(self.0) }
    }
    /// Set the window's flags
    pub fn set_flags(&self, flags: WindowFlags) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_flags(v: il_window, flags: WindowFlags);
        }
        unsafe {
            il_window_set_flags(self.0, flags);
        }
    }
    /// Get whether the window is closing
    pub fn should_close(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_should_close(v: il_window) -> bool;
        }
        unsafe { il_window_should_close(self.0) }
    }
    /// Get whether the window is fullscreen
    pub fn is_fullscreen(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_fullscreen(v: il_window) -> bool;
        }
        unsafe { il_window_is_fullscreen(self.0) }
    }
    /// Get whether the window is hidden
    pub fn is_hidden(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_hidden(v: il_window) -> bool;
        }
        unsafe { il_window_is_hidden(self.0) }
    }
    /// Get whether the window is minimized
    pub fn is_minimized(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_minimized(v: il_window) -> bool;
        }
        unsafe { il_window_is_minimized(self.0) }
    }
    /// Get whether the window is maximized
    pub fn is_maximized(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_maximized(v: il_window) -> bool;
        }
        unsafe { il_window_is_maximized(self.0) }
    }
    /// Toggle fullscreen
    pub fn toggle_fullscreen(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_toggle_fullscreen(v: il_window);
        }
        unsafe {
            il_window_toggle_fullscreen(self.0);
        }
    }
    /// Make the window borderless
    pub fn toggle_borderless_windowed(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_toggle_borderless_windowed(v: il_window);
        }
        unsafe {
            il_window_toggle_borderless_windowed(self.0);
        }
    }
    /// Maximize the window
    pub fn maximize(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_maximize(v: il_window);
        }
        unsafe {
            il_window_maximize(self.0);
        }
    }
    /// Minimize it
    pub fn minimize(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_minimize(v: il_window);
        }
        unsafe {
            il_window_minimize(self.0);
        }
    }
    /// Restore the window from being minimized
    pub fn restore(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_restore(v: il_window);
        }
        unsafe {
            il_window_restore(self.0);
        }
    }
    /// Set the window's icon
    pub fn set_window_icon(&self, img: Image) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_window_icon(v: il_window, img: il_image);
        }
        unsafe {
            il_window_set_window_icon(self.0, img.0);
        }
    }
    /// Set the window title
    pub fn set_window_title(&self, t: String) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_window_title(v: il_window, title: *const c_char);
        }
        let t = CString::from_str(&t).unwrap();
        unsafe {
            il_window_set_window_title(self.0, t.as_ptr());
        }
    }
    /// Set the minimum size of the window
    pub fn set_window_min_size(&self, width: i32, height: i32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_window_min_size(v: il_window, width: i32, height: i32);
        }
        unsafe {
            il_window_set_window_min_size(self.0, width, height);
        }
    }
    /// Set the maximum size of the window
    pub fn set_window_max_size(&self, width: i32, height: i32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_window_max_size(v: il_window, width: i32, height: i32);
        }
        unsafe {
            il_window_set_window_max_size(self.0, width, height);
        }
    }
    /// Set the window's size
    pub fn set_window_size(&self, width: i32, height: i32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_window_size(v: il_window, width: i32, height: i32);
        }
        unsafe {
            il_window_set_window_size(self.0, width, height);
        }
    }
    /// Is this key pressed?
    pub fn is_key_pressed(&self, key: KeyboardKey) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_key_pressed(v: il_window, key: KeyboardKey) -> bool;
        }
        unsafe { il_window_is_key_pressed(self.0, key) }
    }
    /// Is this key held down?
    pub fn is_key_down(&self, key: KeyboardKey) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_key_down(v: il_window, key: KeyboardKey) -> bool;

        }
        unsafe { il_window_is_key_down(self.0, key) }
    }
    /// Was this key released?
    pub fn is_key_released(&self, key: KeyboardKey) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_key_released(v: il_window, key: KeyboardKey) -> bool;
        }
        unsafe { il_window_is_key_released(self.0, key) }
    }
    /// Get the gamepads currently connected to the system.
    pub fn gamepads(&self) -> Vec<Gamepad> {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_gamepads(v: il_window, gamepads: *mut [il_gamepad; 255]);
        }
        let mut gamepads = [unsafe { il_gamepad::null() }; 255];
        unsafe { il_window_gamepads(self.0, &mut gamepads) };
        return gamepads
            .iter()
            .take_while(|f| !f.is_null())
            .map(|f| Gamepad(*f))
            .collect::<_>();
    }

    /// Is this mouse button pressed?
    pub fn is_mouse_button_pressed(&self, button: MouseButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_mouse_button_pressed(v: il_window, button: MouseButton) -> bool;
        }
        unsafe { il_window_is_mouse_button_pressed(self.0, button) }
    }
    /// Is this mouse button held down?
    pub fn is_mouse_button_down(&self, button: MouseButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_mouse_button_down(v: il_window, button: MouseButton) -> bool;
        }
        unsafe { il_window_is_mouse_button_down(self.0, button) }
    }
    /// Is this mouse button released?
    pub fn is_mouse_button_released(&self, button: MouseButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_is_mouse_button_released(v: il_window, button: MouseButton) -> bool;
        }
        unsafe { il_window_is_mouse_button_released(self.0, button) }
    }
    /// Get the position of the mouse in the window
    pub fn get_mouse_position(&self) -> Vec2 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_mouse_position(v: il_window) -> il_vec2;
        }
        Vec2(unsafe { il_window_get_mouse_position(self.0) })
    }
    /// Get the difference in position between the mouse's current position and
    /// last position
    pub fn get_mouse_delta(&self) -> Vec2 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_mouse_delta(v: il_window) -> il_vec2;
        }
        Vec2(unsafe { il_window_get_mouse_delta(self.0) })
    }
    /// Get the mouse wheel's movement.
    pub fn get_mouse_wheel_move(&self) -> Vec2 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_mouse_wheel_move(v: il_window) -> il_vec2;
        }
        Vec2(unsafe { il_window_get_mouse_wheel_move(self.0) })
    }
    /// Set the mouse cursor
    pub fn set_mouse_cursor(&self, cursor: MouseCursor) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_set_mouse_cursor(v: il_window, cursor: MouseCursor);
        }
        unsafe {
            il_window_set_mouse_cursor(self.0, cursor);
        }
    }

    /// Take a screenshot of the current game.
    pub fn take_screenshot(&self, file_name: String) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_take_screenshot(v: il_window, file_name: *const c_char);
        }
        let file_name = CString::from_str(&file_name).unwrap();
        unsafe {
            il_window_take_screenshot(self.0, file_name.as_ptr());
        }
    }
    /// Open this URL in the user's preferred browser.
    pub fn open_url(&self, url: String) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_open_url(v: il_window, url: *const c_char);
        }
        let url = CString::from_str(&url).unwrap();
        unsafe {
            il_window_open_url(self.0, url.as_ptr());
        }
    }

    /// Fetch a list of all the GPUs.
    pub fn get_gpus(&self) -> Vec<GPUInfo> {
        #[link(name = "ioilib")]
        unsafe extern "C" {}
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_gpus(v: il_window, gpus: *mut [il_gpu_info; 255]);
        }
        let mut gpus = [unsafe { il_gpu_info::null() }; 255];
        unsafe { il_window_get_gpus(self.0, &mut gpus) };
        return gpus
            .iter()
            .take_while(|f| !f.is_null())
            .map(|f| GPUInfo(*f))
            .collect::<_>();
    }

    /// Get the name of the key
    pub fn get_key_name(&self, key: KeyboardKey) -> String {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_get_key_name(v: il_window, key: KeyboardKey, buf: *mut [u8; 255]);
        }
        let mut buf = [0; 255];
        unsafe {
            il_window_get_key_name(self.0, key, &mut buf);
        };
        String::from_utf8(buf.to_vec()).unwrap()
    }

    /**
     * Execute the given function within corresponding to the window's lifetime.
     * On desktop platforms this is just a wrapper around
     * while(!win->should_close()) { ... } and it's most likely not what you want
     * due to it being more inconvienent to use. However, if you are making
     * something for the web, it is required, because Javascript/WASM does not
     * like doing the former.
     * Because of the latter requirement, this cannot
     * actually take a C++/Rust function, it has to be a C style function pointer,
     * hence why you should avoid this unless you absolutely need it.
     */
    pub fn r#loop(&self, func: unsafe extern "C" fn()) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_loop(v: il_window, func: unsafe extern "C" fn());
        }
        unsafe { il_window_loop(self.0, func) };
    }

    pub fn backend(&self) -> WindowBackend {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_backend(v: il_window) -> WindowBackend;
        }
        unsafe { il_window_backend(self.0) }
    }
}

// we just recreate this in rust lmao
pub struct WindowBuilder {
    flags: WindowFlags,
    width: u32,
    height: u32,
}

impl WindowBuilder {
    pub fn new() -> Self {
        return Self {
            flags: WindowFlags(0),
            width: 1024,
            height: 768,
        };
    }

    pub fn vsync_hint(&mut self) -> &mut Self {
        self.flags.set_vsync_hint(true);
        self
    }
    pub fn fullscreen_mode(&mut self) -> &mut Self {
        self.flags.set_fullscreen_mode(true);
        self
    }
    pub fn resizable(&mut self) -> &mut Self {
        self.flags.set_window_resizable(true);
        self
    }
    pub fn undecorated(&mut self) -> &mut Self {
        self.flags.set_window_undecorated(true);
        self
    }
    pub fn hidden(&mut self) -> &mut Self {
        self.flags.set_window_hidden(true);
        self
    }
    pub fn minimized(&mut self) -> &mut Self {
        self.flags.set_window_minimized(true);
        self
    }
    pub fn maximized(&mut self) -> &mut Self {
        self.flags.set_window_maximized(true);
        self
    }
    pub fn unfocused(&mut self) -> &mut Self {
        self.flags.set_window_unfocused(true);
        self
    }
    pub fn topmost(&mut self) -> &mut Self {
        self.flags.set_window_topmost(true);
        self
    }
    pub fn transparent(&mut self) -> &mut Self {
        self.flags.set_window_transparent(true);
        self
    }
    pub fn width(&mut self, width: u32) -> &mut Self {
        self.width = width;
        self
    }
    pub fn height(&mut self, height: u32) -> &mut Self {
        self.height = height;
        self
    }

    pub fn build(&self, title: &str) -> Window {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_window_build(
                flags: WindowFlags,
                width: u32,
                height: u32,
                title: *const c_char,
            ) -> il_window;
        }
        let c_title = CString::from_str(title).unwrap();
        Window(unsafe { il_window_build(self.flags, self.width, self.height, c_title.as_ptr()) })
    }
}
