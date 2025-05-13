#pragma once

#include "types.hpp"
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

class Renderer {
public:
  /// Begin the process of rendering to the window.
  virtual void begin_rendering() = 0;
  /// End the process of rendering to the window.
  virtual void end_rendering() = 0;

  /// Begin the process of rendering to the window with a shader.
  virtual void begin_shader_mode() = 0;
  /// End the process of rendering to the window with a shader.
  virtual void end_shader_mode() = 0;

  /// Begin the process of rendering to an off-screen texture.
  virtual void begin_texture_render(Texture &target) = 0;
  /// End the process of rendering to an off-screen texture.
  virtual void end_texture_render() = 0;
  /// Set the shader to be used for the rest of the rendering code.
  virtual void set_shader(Shader *shader) = 0;
  /// Reset the shader being used for the rest of the rendering code.
  virtual void reset_shader() = 0;
  /// Clear the background.
  virtual void clear_background(Color color) = 0;
  /// Get the FPS of the game.
  virtual int64_t fps() = 0;
  /// Set the FPS we should be reaching.
  virtual void set_target_fps(int64_t fps) = 0;
  /// Load a texture from this file name.
  virtual Texture *load_texture(std::string fileName) = 0;
  /// Load a texture from this image.
  virtual Texture *load_texture_from_image(Image image) = 0;
  /// Update this texture with the following data.
  virtual void update_texture(Texture *texture, std::vector<uint8_t>) = 0;
  /// Draw the given texture to the screen.
  virtual void draw_texture(Texture *texture, Rectangle source, Rectangle dest,
                            Vec2 origin, float rotation, Color tint) = 0;
  /// Draw the given text to the screen.
  virtual void draw_text(std::string text, int posX, int posY, int fontSize,
                         Color color) = 0;
  /// Measure the width of the given text given our font and the font size.
  virtual int measure_text(std::string text, int fontSize) = 0;

  /// Load a shader from the given data buffers. First argument must be a vertex
  /// buffer, second must be a fragment buffer. The file format is always
  /// expected to be SPIR-V and it is your responsibility to use the appropriate
  /// tools to convert it based on your operating system, architecture, etc.
  virtual Shader *load_shader(std::vector<uint32_t> vertBuffer,
                              std::vector<uint32_t> fragBuffer) = 0;
};
