#pragma once

#include "types.hpp"
#include <cstdint>
#include <vector>

class Renderer {
public:
  enum class Type {
    Auto = 0,
    Vulkan,
    OpenGL,
  };

  virtual ~Renderer() {};

  /// Begin the process of rendering to the window.
  virtual void begin_rendering() = 0;
  /// End the process of rendering to the window.
  virtual void end_rendering() = 0;
  /// Begin the process of rendering to an off-screen texture.
  virtual void begin_texture_render(Texture *target) = 0;
  /// End the process of rendering to an off-screen texture.
  virtual void end_texture_render() = 0;
  /// Set the shader to be used for the rest of the rendering code.
  virtual void set_shader(class Shader *shader) = 0;
  /// Reset the shader being used for the rest of the rendering code.
  virtual void reset_shader() = 0;

  /// Clear the background to the given color.
  /// !!! For use within texture render mode! The actual screen is cleared on
  /// its own.
  virtual void clear_background(Color color) = 0;
  /// Get the FPS of the game.
  virtual int64_t fps() = 0;
  /// Set the FPS we should be reaching.
  virtual void set_target_fps(int64_t fps) = 0;

  /// Load a texture from this file name.
  IOILIB_EXPORT Texture *load_texture(std::string fileName) {
    return this->load_texture_from_image(Image::from_file(fileName));
  };
  /// Load a texture from this image.
  virtual Texture *load_texture_from_image(Image image) = 0;

  /// Create a blank RGBA8 texture with the given dimensions
  virtual Texture *load_texture_blank(uint32_t width, uint32_t height) = 0;

  /// Create a blank texture with manually specified parameters (width, height,
  /// length of data, image format)
  virtual Texture *load_texture_blank_ex(uint32_t width, uint32_t height,
                                         uint32_t length,
                                         TextureFormat format) = 0;
  /// Update this texture with the following data.
  virtual void update_texture(Texture *texture, std::vector<uint8_t>) = 0;

  struct PolygonDrawPoint {
    Vec2 vec = Vec2(0, 0);
    Color color = Color::white();
  };

  /// Options that can be passed to the texture when drawing it
  struct TextureOptions {
    Texture *texture = nullptr;
    Rectangle source = Rectangle(0, 0, 0, 0);
    Rectangle dest = Rectangle(0, 0, 0, 0);
    Color tint = Color::white();
    bool flippedX = false;
    bool flippedY = false;
    Vec2 origin = Vec2(0, 0);
    double rotation = 0.0;
    std::vector<PolygonDrawPoint> vecs;
    std::vector<uint16_t> indices;
  };

  /// Draw the given texture to the screen (standard version).
  IOILIB_EXPORT void draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Color tint);

  /// Draw the given texture to the screen (multiple options version).
  virtual void draw_texture_opt(TextureOptions options) = 0;

  /// Load a new shader from the given builder.
  /// Does the same thing as Shader::build
  virtual Shader *shader_from_builder(class ShaderBuilder *builder) = 0;

  /// Number of GPUs found on the system.
  virtual size_t gpu_num() = 0;

  /// Load the default shader. The first time this function is called is when
  /// the shader is actually compiled/loaded; subsequent calls return the same
  /// shader.
  //  Note that this is agnostic to the renderer implementation
  IOILIB_EXPORT Shader *default_shader();

  /// Draw the given text to the screen.
  /// Note that this is agnostic to the renderer implementation and requires a
  /// working implementation of loading/drawing textures.
  ///
  /// On use of *dedicated*:
  /// There's a strange bug where, when using the Vulkan renderer and drawing
  /// text that's outlined, with multiple lines using the same font, then it
  /// only ever wants to draw characters that appear in the first line in the
  /// way they're drawn in that line; if you have "abc" in one line and "bcd" in
  /// the next, then change the color of "bcd", you get "  d".
  /// The final "dedicated" parameter is a weird but working solution where we
  /// allocate space for the letters seperately for each instance of the
  /// contents of text. This, naturally, wastes a lot more memory, but it kicks
  /// some sense into the Vulkan renderer and gets things to draw correctly.
  ///
  /// I have no idea why this is specific to the Vulkan renderer? It just does
  /// not show up on OpenGL. Also, I think I recall this happening only on my
  /// AMD card. Alas, dedicated works until I feel like going through the Vulkan
  /// trenches again!
  IOILIB_EXPORT void draw_text(Font *font, std::string text, int posX, int posY,
                               int fontSize, Color color,
                               bool dedicated = false);

  /// Helper function for drawing text with a shadow around it.
  inline void draw_text_outlined(Font *font, std::string text, int posX,
                                 int posY, int fontSize, int shadow_size,
                                 Color color, Color shadowColor,
                                 bool dedicated = true) {
    for (int offy = -shadow_size; offy <= shadow_size; offy++) {
      for (int offx = -shadow_size; offx <= shadow_size; offx++) {
        draw_text(font, text, posX + offx, posY + offy, fontSize, shadowColor,
                  dedicated);
      }
    }
    draw_text(font, text, posX, posY, fontSize, color, dedicated);
  };

  /// Take a screenshot of the renderer and execute the function with the
  /// resulting Image as an argument.
  [[deprecated("doesn't actually work and when it does finally work it'll "
               "probably be moved to the Window class")]]
  virtual void screenshot(void (*)(Image *)) = 0;

  IOILIB_EXPORT void draw_line(Vec2 from, Vec2 to, Color color);
  IOILIB_EXPORT void draw_circle(Vec2 point, float radius, Color color);
  IOILIB_EXPORT void draw_rectangle(Rectangle bounds, Color color);
  IOILIB_EXPORT void draw_triangle(Vec2 point_a, Vec2 point_b, Vec2 point_c,
                                   Color color);

  IOILIB_EXPORT void draw_polygon(std::vector<PolygonDrawPoint> vecs,
                                  std::vector<uint16_t> indices);

  /// Measure the width of the given text given our font and the font size.
  /// Note that this is agnostic to the renderer implementation
  // int measure_text(std::string text, int fontSize);
};
