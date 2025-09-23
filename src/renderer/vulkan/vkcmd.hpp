#pragma once

#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <string>

// Vulkan Renderer Command Type
class VRCT {
public:
  class ClearBackground {
  public:
    Color color;
    ClearBackground(Color color) : color(color) {};
  };

  class DrawTexture {

  public:
    Renderer::TextureOptions opts;

    DrawTexture(Renderer::TextureOptions opts) : opts(opts) {};
  };

  class UpdateTexture {
  public:
    Texture *texture;

    UpdateTexture(Texture *texture) : texture(texture) {};
  };

  class TextureCopy {
  public:
    Texture *srcTexture;
    // not to be confused with the destination texture that all the other
    // commands correspond to, this is where the texture is copied to
    Texture *destTexture;
    Vec2 source;
    Vec2 dest;

    TextureCopy(Texture *srcTexture, Texture *destTexture, Vec2 source,
                Vec2 dest)
        : srcTexture(srcTexture), destTexture(destTexture), source(source),
          dest(dest) {}
  };
};

// Vulkan Renderer Command
class VRC {
public:
  Texture *dstTexture;

  enum class Type {
    None,
    ClearBackground,
    DrawTexture,
    UpdateTexture,
    TextureCopy,
  } type;
  union Variant {
    uint8_t none = 0;
    VRCT::ClearBackground a;
    VRCT::DrawTexture b;
    VRCT::UpdateTexture c;
    VRCT::TextureCopy d;
  } variant;

private:
  VRC(Texture *dstTexture, Type type, Variant un)
      : dstTexture(dstTexture), type(type), variant(un) {};

public:
  VRC() : type(Type::None), variant(Variant{.none = 0}) {};

  static VRC clear_background_cmd(Texture *dstTexture,
                                  VRCT::ClearBackground var) {
    return VRC(dstTexture, Type::ClearBackground, Variant{.a = var});
  };
  static VRC draw_texture_cmd(Texture *dstTexture, VRCT::DrawTexture var) {
    return VRC(dstTexture, Type::DrawTexture, Variant{.b = var});
  };
  static VRC update_texture_cmd(Texture *dstTexture, VRCT::UpdateTexture var) {
    return VRC(dstTexture, Type::UpdateTexture, Variant{.c = var});
  }
  static VRC copy_texture_cmd(VRCT::TextureCopy var) {
    return VRC(NULL, Type::TextureCopy, Variant{.d = var});
  };
};
