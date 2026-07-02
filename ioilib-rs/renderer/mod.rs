use std::{ffi::CString, os::raw::c_char, str::FromStr};

use crate::{
    gen_wrapper,
    shader::{Shader, il_shader},
    types::{
        Color, Font, Image, Rectangle, Texture, TextureFormat, Vec2, il_color, il_font, il_image,
        il_rectangle, il_texture, il_vec2,
    },
};

gen_wrapper!(il_renderer, Renderer, "Renderer");
gen_wrapper!(
    il_texture_options,
    TextureOptions,
    "Options that can be passed to the texture when drawing it"
);

gen_wrapper!(
    il_polygon_draw_point,
    PolygonDrawPoint,
    "polygon draw point"
);

/*
struct TextureOptions {
  Texture *texture = nullptr;
  Rectangle source = Rectangle(0, 0, 0, 0);
  Rectangle dest = Rectangle(0, 0, 0, 0);
  Color tint = Color::white();
  bool flippedX = false;
  bool flippedY = false;
  Vec2 origin = Vec2(0, 0);
  double rotation = 0.0;
}; */

impl Renderer {
    /// Begin the process of rendering to the window.
    pub fn begin_rendering(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_begin_rendering(v: il_renderer);
        }
        unsafe {
            il_renderer_begin_rendering(self.0);
        }
    }
    /// End the process of rendering to the window.
    pub fn end_rendering(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_end_rendering(v: il_renderer);
        }
        unsafe {
            il_renderer_end_rendering(self.0);
        }
    }
    /// Begin the process of rendering to an off-screen texture.
    pub fn begin_texture_render(&self, target: &Texture) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_begin_texture_render(v: il_renderer, target: il_texture);
        }
        unsafe {
            il_renderer_begin_texture_render(self.0, target.0);
        }
    }
    /// End the process of rendering to an off-screen texture.
    pub fn end_texture_render(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_end_texture_render(v: il_renderer);
        }
        unsafe {
            il_renderer_end_texture_render(self.0);
        }
    }
    /// Set the shader to be used for the rest of the rendering code.
    pub fn set_shader(&self, shader: Shader) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_set_shader(v: il_renderer, shader: il_shader);
        }
        unsafe { il_renderer_set_shader(self.0, shader.0) }
    }
    /// Reset the shader being used for the rest of the rendering code.
    pub fn reset_shader(&self) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_reset_shader(v: il_renderer);
        }
        unsafe { il_renderer_reset_shader(self.0) }
    }
    /// Clear the background to the given color.
    /// !!! For use within texture render mode! The actual screen is cleared on
    /// its own.
    pub fn clear_background(&self, color: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_clear_background(v: il_renderer, color: il_color);
        }
        unsafe { il_renderer_clear_background(self.0, color.0) }
    }
    /// Get the FPS of the game.
    pub fn fps(&self) -> i64 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_fps(v: il_renderer) -> i64;
        }
        unsafe { il_renderer_fps(self.0) }
    }
    /// Set the FPS we should be reaching.
    pub fn set_target_fps(&self, target: i64) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_set_target_fps(v: il_renderer, target: i64);
        }
        unsafe { il_renderer_set_target_fps(self.0, target) }
    }
    /// Load a texture from this file name.
    pub fn load_texture(&self, filename: String) -> Texture {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_load_texture(v: il_renderer, filename: *const c_char) -> il_texture;
        }
        let filename = CString::from_str(&filename).unwrap();
        Texture(unsafe { il_renderer_load_texture(self.0, filename.as_ptr()) })
    }
    /// Load a texture from this image.
    pub fn load_texture_from_image(&self, image: Image) -> Texture {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_load_texture_from_image(v: il_renderer, image: il_image) -> il_texture;
        }
        Texture(unsafe { il_renderer_load_texture_from_image(self.0, image.0) })
    }
    /// Create a blank RGBA8 texture with the given dimensions
    pub fn load_texture_blank(&self, width: u32, height: u32) -> Texture {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_load_texture_blank(
                v: il_renderer,
                width: u32,
                height: u32,
            ) -> il_texture;
        }
        Texture(unsafe { il_renderer_load_texture_blank(self.0, width, height) })
    }
    /// Create a blank texture with manually specified parameters (width, height,
    /// length of data, image format)
    pub fn load_texture_blank_ex(
        &self,
        width: u32,
        height: u32,
        length: u32,
        format: TextureFormat,
    ) -> Texture {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_load_texture_blank_ex(
                v: il_renderer,
                width: u32,
                height: u32,
                length: u32,
                format: TextureFormat,
            ) -> il_texture;
        }
        Texture(unsafe { il_renderer_load_texture_blank_ex(self.0, width, height, length, format) })
    }
    /// Update this texture with the following data.
    pub fn update_texture(&self, texture: Texture, data: Vec<u8>) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_update_texture(
                v: il_renderer,
                t: il_texture,
                data: *const u8,
                data_len: usize,
            );
        }
        unsafe {
            il_renderer_update_texture(self.0, texture.0, data.as_ptr(), data.len());
        }
    }
    /// Draw the given texture to the screen (standard version).
    pub fn draw_texture(&self, texture: &Texture, source: Rectangle, dest: Rectangle, tint: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_texture(
                v: il_renderer,
                t: il_texture,
                source: il_rectangle,
                dest: il_rectangle,
                tint: il_color,
            );
        }
        unsafe {
            il_renderer_draw_texture(self.0, texture.0, source.0, dest.0, tint.0);
        }
    }
    /// Draw the given texture to the screen (multiple options version).
    pub fn draw_texture_opt(&self, options: TextureOptions) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_texture_opt(v: il_renderer, options: il_texture_options);
        }
        unsafe {
            il_renderer_draw_texture_opt(self.0, options.0);
        }
    }
    /// Load a new shader from the given builder.
    // pub fn shader_from_builder(&self, )
    /// Number of GPUs found on the system.
    pub fn gpu_num(&self) -> usize {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_gpu_num(v: il_renderer) -> usize;
        }
        unsafe { il_renderer_gpu_num(self.0) }
    }
    /// Load the default shader. The first time this function is called is when
    /// the shader is actually compiled/loaded; subsequent calls return the same
    /// shader.
    pub fn default_shader(&self) -> Shader {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_default_shader(v: il_renderer) -> il_shader;
        }
        Shader(unsafe { il_renderer_default_shader(self.0) })
    }
    /// Draw the given text to the screen
    pub fn draw_text(
        &self,
        font: &Font,
        text: String,
        pos_x: i32,
        pos_y: i32,
        font_size: i32,
        color: Color,
    ) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_text(
                v: il_renderer,
                font: il_font,
                text: *const c_char,
                pos_x: i32,
                pos_y: i32,
                font_size: i32,
                color: il_color,
            );
        }
        let text = CString::from_str(&text).unwrap();
        unsafe {
            il_renderer_draw_text(
                self.0,
                font.0,
                text.as_ptr(),
                pos_x,
                pos_y,
                font_size,
                color.0,
            );
        }
    }

    /// Take a screenshot of the renderer and execute the function with the
    /// resulting Image as an argument.
    /// NOTE: this is known not to actually work, it should be fixed if any game wants to use it.
    pub fn screenshot(&self, func: extern "C" fn(il_image)) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_screenshot(v: il_renderer, func: extern "C" fn(il_image));
        }
        unsafe {
            il_renderer_screenshot(self.0, func);
        }
    }

    pub fn draw_line(&self, from: Vec2, to: Vec2, color: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_line(v: il_renderer, from: il_vec2, to: il_vec2, color: il_color);
        }
        unsafe {
            il_renderer_draw_line(self.0, from.0, to.0, color.0);
        }
    }
    pub fn draw_circle(&self, point: Vec2, radius: f32, color: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_circle(
                v: il_renderer,
                point: il_vec2,
                radius: f32,
                color: il_color,
            );
        }
        unsafe {
            il_renderer_draw_circle(self.0, point.0, radius, color.0);
        }
    }
    pub fn draw_rectangle(&self, bounds: Rectangle, color: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_rectangle(v: il_renderer, bounds: il_rectangle, color: il_color);
        }
        unsafe {
            il_renderer_draw_rectangle(self.0, bounds.0, color.0);
        }
    }
    pub fn draw_triangle(&self, point_a: Vec2, point_b: Vec2, point_c: Vec2, color: Color) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_triangle(
                v: il_renderer,
                point_a: il_vec2,
                point_b: il_vec2,
                point_c: il_vec2,
                color: il_color,
            );
        }
        unsafe {
            il_renderer_draw_triangle(self.0, point_a.0, point_b.0, point_c.0, color.0);
        }
    }
    pub fn draw_polygon(&self, vecs: Vec<PolygonDrawPoint>, mut indices: Vec<u16>) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_renderer_draw_polygon(
                v: il_renderer,
                vecs: *mut il_polygon_draw_point,
                vecs_len: usize,
                indices: *mut u16,
                indices_len: usize,
            );
        }
        unsafe {
            il_renderer_draw_polygon(
                self.0,
                vecs.iter().map(|f| f.0).collect::<Vec<_>>().as_mut_ptr(),
                vecs.len(),
                indices.as_mut_ptr(),
                indices.len(),
            );
        }
    }
}
