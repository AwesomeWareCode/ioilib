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
  /// Begin the process of rendering to an off-screen texture.
  virtual void begin_texture_render(Texture *target) = 0;
  /// End the process of rendering to an off-screen texture.
  virtual void end_texture_render() = 0;
  /// Set the shader to be used for the rest of the rendering code.
  virtual void set_shader(Shader *shader) = 0;
  /// Reset the shader being used for the rest of the rendering code.
  virtual void reset_shader() = 0;
  /// Clear the background to the given color.
  /// !!! This is a prototyping function and should not be used in shipped
  /// games/projects. On the Vulkan backend, we have to do implement in a way
  /// that not all GPU vendors like, but the proper way to do it messes with how
  /// we draw textures. The solution to that would be either to severely waste
  /// memory by loading a new shader for each texture, or have a seperate
  /// "TextureShader" type that is a duplicate of that type with one change
  /// made. So the solution we go with is just discouraging the use of this
  /// function; you should instead just draw a texture or a rectangle to clear
  /// the background.
  virtual void clear_background(Color color) = 0;
  /// Get the FPS of the game.
  virtual int64_t fps() = 0;
  /// Set the FPS we should be reaching.
  virtual void set_target_fps(int64_t fps) = 0;

  /// Load a texture from this file name.
  Texture *load_texture(std::string fileName) {
    return this->load_texture_from_image(Image::from_file(fileName));
  };
  /// Load a texture from this image.
  virtual Texture *load_texture_from_image(Image image) = 0;

  /// Create a blank texture with the given dimensions.
  virtual Texture *load_texture_blank(uint32_t width, uint32_t height) = 0;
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

  Shader *default_shader();

  /// Load a shader from the given strings. Expected to be GLSL. Compiled at
  /// runtime.
  virtual Shader *load_shader(std::string vertShader,
                              std::string fragShader) = 0;

  /// Number of GPUs found on the system.
  virtual size_t gpu_num() = 0;
};
