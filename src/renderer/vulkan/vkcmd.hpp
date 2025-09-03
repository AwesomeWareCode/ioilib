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
    Renderer::TextureOptions *opts;

    DrawTexture(Renderer::TextureOptions *opts) : opts(opts) {};
  };

  class DrawText {
  public:
    const char *mText;
    int mPosX;
    int mPosY;
    int mFontSize;
    Color color;

    DrawText(std::string text, int posX, int posY, int fontSize, Color color)
        : mText(text.c_str()), mPosX(posX), mPosY(posY), mFontSize(fontSize),
          color(color) {};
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
  } type;
  union Variant {
    uint8_t none = 0;
    VRCT::ClearBackground a;
    VRCT::DrawTexture b;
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
};