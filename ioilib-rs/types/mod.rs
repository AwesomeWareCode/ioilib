#![allow(non_camel_case_types)]
use std::ffi::CString;
use std::os::raw::c_char;
use std::path::PathBuf;
use std::str::FromStr;

use crate::shader::Shader;

use crate::gen_wrapper;

gen_wrapper!(il_vec2, Vec2, "Two-component vector");
gen_wrapper!(il_vec3, Vec3, "Three-component vector");
gen_wrapper!(il_vec4, Vec4, "Four-component vector");
gen_wrapper!(il_color, Color, "Color, 4 components, RGBA");
gen_wrapper!(il_rectangle, Rectangle, "Rectangle, 4 components");
gen_wrapper!(
    il_image,
    Image,
    "Image, pixel data stored in CPU memory (RAM)"
);
gen_wrapper!(
    il_texture,
    Texture,
    "Texture, tex data stored in GPU memory (VRAM)"
);
gen_wrapper!(il_font, Font, "Font.");

impl Vec2 {
    pub fn new(x: i32, y: i32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec2_construct(x: i32, y: i32) -> il_vec2;
        }
        return Self(unsafe { il_vec2_construct(x, y) });
    }
    pub fn x(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec2_get_x(v: il_vec2) -> f32;
        }
        return unsafe { il_vec2_get_x(self.0) };
    }
    pub fn y(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec2_get_y(v: il_vec2) -> f32;
        }
        return unsafe { il_vec2_get_y(self.0) };
    }
    pub fn set_x(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec2_set_x(v: il_vec2, v: f32);
        }
        return unsafe { il_vec2_set_x(self.0, v) };
    }
    pub fn set_y(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec2_set_y(v: il_vec2, v: f32);
        }
        return unsafe { il_vec2_set_y(self.0, v) };
    }
}

impl Vec3 {
    pub fn new(x: i32, y: i32, z: i32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_construct(x: i32, y: i32, z: i32) -> il_vec3;
        }
        return Self(unsafe { il_vec3_construct(x, y, z) });
    }
    pub fn x(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_get_x(v: il_vec3) -> f32;
        }
        return unsafe { il_vec3_get_x(self.0) };
    }
    pub fn y(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_get_y(v: il_vec3) -> f32;
        }
        return unsafe { il_vec3_get_y(self.0) };
    }
    pub fn z(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_get_z(v: il_vec3) -> f32;
        }
        return unsafe { il_vec3_get_z(self.0) };
    }
    pub fn set_x(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_set_x(v: il_vec3, v: f32);
        }
        return unsafe { il_vec3_set_x(self.0, v) };
    }
    pub fn set_y(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_set_y(v: il_vec3, v: f32);
        }
        return unsafe { il_vec3_set_y(self.0, v) };
    }
    pub fn set_z(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec3_set_z(v: il_vec3, v: f32);
        }
        return unsafe { il_vec3_set_z(self.0, v) };
    }
}

impl Vec4 {
    pub fn new(x: i32, y: i32, z: i32, w: i32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_construct(x: i32, y: i32, z: i32, w: i32) -> il_vec4;
        }
        return Self(unsafe { il_vec4_construct(x, y, z, w) });
    }
    pub fn x(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_get_x(v: il_vec4) -> f32;
        }
        return unsafe { il_vec4_get_x(self.0) };
    }
    pub fn y(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_get_y(v: il_vec4) -> f32;
        }
        return unsafe { il_vec4_get_y(self.0) };
    }
    pub fn z(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_get_z(v: il_vec4) -> f32;
        }
        return unsafe { il_vec4_get_z(self.0) };
    }
    pub fn w(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_get_w(v: il_vec4) -> f32;
        }
        return unsafe { il_vec4_get_w(self.0) };
    }
    pub fn set_x(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_set_x(v: il_vec4, v: f32);
        }
        return unsafe { il_vec4_set_x(self.0, v) };
    }
    pub fn set_y(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_set_y(v: il_vec4, v: f32);
        }
        return unsafe { il_vec4_set_y(self.0, v) };
    }
    pub fn set_z(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_set_z(v: il_vec4, v: f32);
        }
        return unsafe { il_vec4_set_z(self.0, v) };
    }
    pub fn set_w(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_vec4_set_w(v: il_vec4, v: f32);
        }
        return unsafe { il_vec4_set_w(self.0, v) };
    }
}

impl Color {
    pub fn from_rgb(r: i32, g: i32, b: i32, a: i32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_from_rgb(x: i32, y: i32, z: i32, w: i32) -> il_color;
        }
        return Self(unsafe { il_color_from_rgb(r, g, b, a) });
    }
    pub fn r(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_get_r(v: il_color) -> f32;
        }
        return unsafe { il_color_get_r(self.0) };
    }
    pub fn g(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_get_g(v: il_color) -> f32;
        }
        return unsafe { il_color_get_g(self.0) };
    }
    pub fn b(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_get_b(v: il_color) -> f32;
        }
        return unsafe { il_color_get_b(self.0) };
    }
    pub fn a(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_get_a(v: il_color) -> f32;
        }
        return unsafe { il_color_get_a(self.0) };
    }
    pub fn set_r(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_set_r(v: il_color, v: f32);
        }
        return unsafe { il_color_set_r(self.0, v) };
    }
    pub fn set_g(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_set_g(v: il_color, v: f32);
        }
        return unsafe { il_color_set_g(self.0, v) };
    }
    pub fn set_b(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_set_b(v: il_color, v: f32);
        }
        return unsafe { il_color_set_b(self.0, v) };
    }
    pub fn set_a(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_color_set_a(v: il_color, v: f32);
        }
        return unsafe { il_color_set_a(self.0, v) };
    }

    pub fn lightgray() -> Self {
        return Self::from_rgb(200, 200, 200, 255);
    }
    pub fn gray() -> Self {
        return Self::from_rgb(130, 130, 130, 255);
    }
    pub fn darkgray() -> Self {
        return Self::from_rgb(80, 80, 80, 255);
    }
    pub fn yellow() -> Self {
        return Self::from_rgb(253, 249, 0, 255);
    }
    pub fn gold() -> Self {
        return Self::from_rgb(255, 203, 0, 255);
    }
    pub fn orange() -> Self {
        return Self::from_rgb(255, 161, 0, 255);
    }
    pub fn pink() -> Self {
        return Self::from_rgb(255, 109, 194, 255);
    }
    pub fn red() -> Self {
        return Self::from_rgb(230, 41, 55, 255);
    }
    pub fn maroon() -> Self {
        return Self::from_rgb(190, 33, 55, 255);
    }
    pub fn green() -> Self {
        return Self::from_rgb(0, 228, 48, 255);
    }
    pub fn lime() -> Self {
        return Self::from_rgb(0, 158, 47, 255);
    }
    pub fn darkgreen() -> Self {
        return Self::from_rgb(0, 117, 44, 255);
    }
    pub fn skyblue() -> Self {
        return Self::from_rgb(102, 191, 255, 255);
    }
    pub fn blue() -> Self {
        return Self::from_rgb(0, 121, 241, 255);
    }
    pub fn darkblue() -> Self {
        return Self::from_rgb(0, 82, 172, 255);
    }
    pub fn purple() -> Self {
        return Self::from_rgb(200, 122, 255, 255);
    }
    pub fn violet() -> Self {
        return Self::from_rgb(135, 60, 190, 255);
    }
    pub fn darkpurple() -> Self {
        return Self::from_rgb(112, 31, 126, 255);
    }
    pub fn beige() -> Self {
        return Self::from_rgb(211, 176, 131, 255);
    }
    pub fn brown() -> Self {
        return Self::from_rgb(127, 106, 79, 255);
    }
    pub fn darkbrown() -> Self {
        return Self::from_rgb(76, 63, 47, 255);
    }
    pub fn white() -> Self {
        return Self::from_rgb(255, 255, 255, 255);
    }
    pub fn black() -> Self {
        return Self::from_rgb(0, 0, 0, 255);
    }
    pub fn transparent() -> Self {
        return Self::from_rgb(0, 0, 0, 0);
    }
    pub fn magenta() -> Self {
        return Self::from_rgb(255, 0, 255, 255);
    }
}

impl Rectangle {
    pub fn new(x: i32, y: i32, width: i32, height: i32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_construct(x: i32, y: i32, z: i32, w: i32) -> il_rectangle;
        }
        return Self(unsafe { il_rectangle_construct(x, y, width, height) });
    }
    pub fn x(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_get_x(v: il_rectangle) -> f32;
        }
        return unsafe { il_rectangle_get_x(self.0) };
    }
    pub fn y(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_get_y(v: il_rectangle) -> f32;
        }
        return unsafe { il_rectangle_get_y(self.0) };
    }
    pub fn width(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_get_width(v: il_rectangle) -> f32;
        }
        return unsafe { il_rectangle_get_width(self.0) };
    }
    pub fn height(&self) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_get_height(v: il_rectangle) -> f32;
        }
        return unsafe { il_rectangle_get_height(self.0) };
    }
    pub fn set_x(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_set_x(v: il_rectangle, v: f32);
        }
        return unsafe { il_rectangle_set_x(self.0, v) };
    }
    pub fn set_y(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_set_y(v: il_rectangle, v: f32);
        }
        return unsafe { il_rectangle_set_y(self.0, v) };
    }
    pub fn set_width(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_set_width(v: il_rectangle, v: f32);
        }
        return unsafe { il_rectangle_set_width(self.0, v) };
    }
    pub fn set_height(&self, v: f32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_rectangle_set_height(v: il_rectangle, v: f32);
        }
        return unsafe { il_rectangle_set_height(self.0, v) };
    }
}

impl Image {
    /// Open the image located at the path specified. The image’s format is
    /// determined from the path’s file extension.
    pub fn from_file(file: impl Into<String>) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_from_file(file: *const c_char) -> il_image;
        }
        let file = file.into();
        let c_file = CString::from_str(&file).unwrap();

        return Self(unsafe { il_image_from_file(c_file.as_ptr()) });
    }
    /// Create a new image from the given byte array that represents a file
    /// format.
    pub fn from_mem(data: Vec<u8>, fmt: ImageFormat) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_from_mem(data: *const u8, data_len: usize, fmt: ImageFormat) -> il_image;
        }
        Self(unsafe { il_image_from_mem(data.as_ptr(), data.len(), fmt) })
    }
    /// Create a new image from the given RGBA8 byte array
    pub fn from_raw(width: u32, height: u32, data: Vec<u8>) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_from_raw(
                width: u32,
                height: u32,
                data: *const u8,
                data_len: usize,
            ) -> il_image;
        }
        Self(unsafe { il_image_from_raw(width, height, data.as_ptr(), data.len()) })
    }

    pub fn blank(width: u32, height: u32) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_blank(width: u32, height: u32) -> il_image;
        }
        Self(unsafe { il_image_blank(width, height) })
    }

    pub fn width(&self) -> u32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_width(ptr: il_image) -> u32;
        }
        return unsafe { il_image_get_width(self.0) };
    }
    pub fn height(&self) -> u32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_height(ptr: il_image) -> u32;
        }
        return unsafe { il_image_get_height(self.0) };
    }
    pub fn channels(&self) -> u8 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_channels(ptr: il_image) -> u8;
        }
        return unsafe { il_image_get_channels(self.0) };
    }
    pub fn channel_stride(&self) -> usize {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_channel_stride(ptr: il_image) -> usize;
        }
        return unsafe { il_image_get_channel_stride(self.0) };
    }
    pub fn width_stride(&self) -> usize {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_width_stride(ptr: il_image) -> usize;
        }
        return unsafe { il_image_get_width_stride(self.0) };
    }
    pub fn height_stride(&self) -> usize {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_image_get_height_stride(ptr: il_image) -> usize;
        }
        return unsafe { il_image_get_height_stride(self.0) };
    }
}

// Texture, tex data stored in GPU memory (VRAM)
impl Texture {
    pub fn width(&self) -> u32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_get_width(ptr: il_texture) -> u32;
        }
        return unsafe { il_texture_get_width(self.0) };
    }
    pub fn height(&self) -> u32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_get_height(ptr: il_texture) -> u32;
        }
        return unsafe { il_texture_get_height(self.0) };
    }
    pub fn set_filter(&self, filter: TextureFilter) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_set_filter(ptr: il_texture, filter: TextureFilter);
        }
        unsafe { il_texture_set_filter(self.0, filter) };
    }
    pub fn set_wrap(&self, wrap: TextureWrap) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_set_wrap(ptr: il_texture, wrap: TextureWrap);
        }
        unsafe { il_texture_set_wrap(self.0, wrap) };
    }
    pub fn set_shader(&self, _shader: Shader) {
        /*  */
    }

    pub fn bounding_box(&self) -> Rectangle {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_bounding_box(ptr: il_texture) -> il_rectangle;
        }
        Rectangle(unsafe { il_texture_bounding_box(self.0) })
    }

    pub fn copy_texture(&self, src: Vec2, dest: Vec2, tx: &mut Texture) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_texture_copy_texture(
                ptr: il_texture,
                src: il_vec2,
                dest: il_vec2,
                tx: il_texture,
            ) -> il_rectangle;
        }
        unsafe { il_texture_copy_texture(self.0, src.0, dest.0, tx.0) };
    }
}

impl Font {
    pub fn from_file(path: impl Into<PathBuf>) -> Self {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_font_from_file(file: *const c_char) -> il_font;
        }
        let file = path.into();
        let c_file = CString::from_str(&file.to_string_lossy()).unwrap();

        return Self(unsafe { il_font_from_file(c_file.as_ptr()) });
    }
    pub fn set_shader(&self, _shader: Shader) {
        /*  */
    }
}

#[repr(C)]
pub enum ImageFormat {
    Png = 0,
    Jpeg,
    Gif,
    WebP,
    Pnm,
    Tiff,
    Tga,
    Dds,
    Bmp,
    Ico,
    Hdr,
    OpenExr,
    Farbfeld,
    Avif,
    Qoi,
    Pcx,
    Unsupported,
}

#[repr(C)]
pub enum ImageFilterType {
    Nearest = 0,
    Triangle,
    CatmullRom,
    Gaussian,
    Lanczos3,
}

#[repr(C)]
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

// Texture parameters: filter mode
// NOTE 1: Filtering considers mipmaps if available in the texture
// NOTE 2: Filter is accordingly set for minification and magnification
#[repr(C)]
pub enum TextureFilter {
    Point,  // No filter, just pixel approximation
    Linear, // Linear filtering
}

// Texture parameters: wrap mode
#[repr(C)]
pub enum TextureWrap {
    Repeat = 0,   // Repeats texture in tiled mode
    Clamp,        // Clamps texture to edge pixel in tiled mode
    MirrorRepeat, // Mirrors and repeats the texture in tiled mode
    MirrorClamp,  // Mirrors and clamps to border the texture in tiled
                  // mode
}

// Keyboard keys
#[repr(C)]
pub enum KeyboardKey {
    Null = 0,      // Key: NULL, used for no key pressed
    APOSTROPHE,    // Key: '
    COMMA,         // Key: ,
    MINUS,         // Key: -
    PERIOD,        // Key: .
    SLASH,         // Key: /
    ZERO,          // Key: 0
    ONE,           // Key: 1
    TWO,           // Key: 2
    THREE,         // Key: 3
    FOUR,          // Key: 4
    FIVE,          // Key: 5
    SIX,           // Key: 6
    SEVEN,         // Key: 7
    EIGHT,         // Key: 8
    NINE,          // Key: 9
    SEMICOLON,     // Key: ;
    EQUAL,         // Key: =
    A,             // Key: A | a
    B,             // Key: B | b
    C,             // Key: C | c
    D,             // Key: D | d
    E,             // Key: E | e
    F,             // Key: F | f
    G,             // Key: G | g
    H,             // Key: H | h
    I,             // Key: I | i
    J,             // Key: J | j
    K,             // Key: K | k
    L,             // Key: L | l
    M,             // Key: M | m
    N,             // Key: N | n
    O,             // Key: O | o
    P,             // Key: P | p
    Q,             // Key: Q | q
    R,             // Key: R | r
    S,             // Key: S | s
    T,             // Key: T | t
    U,             // Key: U | u
    V,             // Key: V | v
    W,             // Key: W | w
    X,             // Key: X | x
    Y,             // Key: Y | y
    Z,             // Key: Z | z
    LEFT_BRACKET,  // Key: [
    BACKSLASH,     // Key: '\'
    RIGHT_BRACKET, // Key: ]
    GRAVE,         // Key: `
    SPACE,         // Key: Space
    ESCAPE,        // Key: Esc
    ENTER,         // Key: Enter
    TAB,           // Key: Tab
    BACKSPACE,     // Key: Backspace
    INSERT,        // Key: Ins
    Delete,        // Key: Del
    RIGHT,         // Key: Cursor right
    LEFT,          // Key: Cursor left
    DOWN,          // Key: Cursor down
    UP,            // Key: Cursor up
    PAGE_UP,       // Key: Page up
    PAGE_DOWN,     // Key: Page down
    HOME,          // Key: Home
    END,           // Key: End
    CAPS_LOCK,     // Key: Caps lock
    SCROLL_LOCK,   // Key: Scroll down
    NUM_LOCK,      // Key: Num lock
    PRINT_SCREEN,  // Key: Print screen
    PAUSE,         // Key: Pause
    F1,            // Key: F1
    F2,            // Key: F2
    F3,            // Key: F3
    F4,            // Key: F4
    F5,            // Key: F5
    F6,            // Key: F6
    F7,            // Key: F7
    F8,            // Key: F8
    F9,            // Key: F9
    F10,           // Key: F10
    F11,           // Key: F11
    F12,           // Key: F12
    LEFT_SHIFT,    // Key: Shift left
    LEFT_CONTROL,  // Key: Control left
    LEFT_ALT,      // Key: Alt left
    LEFT_SUPER,    // Key: Super left
    RIGHT_SHIFT,   // Key: Shift right
    RIGHT_CONTROL, // Key: Control right
    RIGHT_ALT,     // Key: Alt right
    RIGHT_SUPER,   // Key: Super right
    KB_MENU,       // Key: KB menu
    KP_0,          // Key: Keypad 0
    KP_1,          // Key: Keypad 1
    KP_2,          // Key: Keypad 2
    KP_3,          // Key: Keypad 3
    KP_4,          // Key: Keypad 4
    KP_5,          // Key: Keypad 5
    KP_6,          // Key: Keypad 6
    KP_7,          // Key: Keypad 7
    KP_8,          // Key: Keypad 8
    KP_9,          // Key: Keypad 9
    KP_DECIMAL,    // Key: Keypad .
    KP_DIVIDE,     // Key: Keypad /
    KP_MULTIPLY,   // Key: Keypad *
    KP_SUBTRACT,   // Key: Keypad -
    KP_ADD,        // Key: Keypad +
    KP_ENTER,      // Key: Keypad Enter
    KP_EQUAL,      // Key: Keypad =
}

// Mouse buttons
#[repr(C)]
pub enum MouseButton {
    Left = 0,    // Mouse button left
    Right = 1,   // Mouse button right
    Middle = 2,  // Mouse button middle (pressed wheel)
    Side = 3,    // Mouse button side (advanced mouse device)
    Extra = 4,   // Mouse button extra (advanced mouse device)
    Forward = 5, // Mouse button forward (advanced mouse device)
    Back = 6,    // Mouse button back (advanced mouse device)
}

// Mouse cursor
#[repr(C)]
pub enum MouseCursor {
    Default = 0,      // Default pointer shape
    Arrow = 1,        // Arrow shape
    IBeam = 2,        // Text writing cursor shape
    Crosshair = 3,    // Cross shape
    PointingHand = 4, // Pointing hand cursor
    ResizeEW = 5,     // Horizontal resize/move arrow shape
    ResizeNS = 6,     // Vertical resize/move arrow shape
    ResizeNWSE = 7,   // Top-left to bottom-right diagonal resize/move arrow shape
    ResizeNESW = 8,   // The top-right to bottom-left diagonal resize/move arrow shape
    ResizeAll = 9,    // The omnidirectional resize/move cursor shape
    NotAllowed = 10,  // The operation-not-allowed shape
}
