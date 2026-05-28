#pragma once

#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"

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

  class Screenshot {

  public:
    void (*function)(Image *);

    Screenshot(void (*f)(Image *)) : function(f) {};
  };

  class DrawPolygon {

  public:
    std::vector<Renderer::PolygonDrawPoint> *vecs = nullptr;
    std::vector<uint16_t> *indices = nullptr;
    DrawPolygon(std::vector<Renderer::PolygonDrawPoint> vecs,
                std::vector<uint16_t> indices)
        : vecs(new std::vector<Renderer::PolygonDrawPoint>(vecs)),
          indices(new std::vector<uint16_t>(indices)) {};
    ~DrawPolygon() {
      if (vecs) {
        // delete vecs;
        // vecs = nullptr;
      }
      if (indices) {
        // delete indices;
        // indices = nullptr;
      }
    }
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
    Screenshot,
    DrawPolygon,
  } type;
  union Variant {
    uint64_t none = 0;
    VRCT::ClearBackground a;
    VRCT::DrawTexture b;
    VRCT::UpdateTexture c;
    VRCT::Screenshot d;
    VRCT::DrawPolygon e;

    // Variant(Variant &other);
    ~Variant() {};
  } variant;

private:
  VRC(Texture *dstTexture, Type type, Variant un)
      : dstTexture(dstTexture), type(type), variant(un) {};

public:
  VRC() : type(Type::None), variant(Variant{.none = 0}) {};

  ~VRC() {}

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
  static VRC screenshot(VRCT::Screenshot var) {
    return VRC(nullptr, Type::Screenshot, Variant{.d = var});
  }
  static VRC draw_polygon_cmd(Texture *dstTexture, VRCT::DrawPolygon var) {
    return VRC(dstTexture, Type::DrawPolygon,
               Variant{.e = VRCT::DrawPolygon(var)});
  }
};

class draw_texture_state *create_draw_texture_state();

struct TextureCopyCommand {
public:
  Texture *srcTexture;
  Texture *destTexture;
  Vec2 source;
  Vec2 dest;
};
