#pragma once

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
    Texture *texture;
    Rectangle source;
    Rectangle dest;
    Vec2 origin;
    float rotation;
    Color tint;

    DrawTexture(Texture *texture, Rectangle source, Rectangle dest, Vec2 origin,
                float rotation, Color tint)
        : texture(texture), source(source), dest(dest), origin(origin),
          rotation(rotation), tint(tint) {};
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
    DrawText,
  } type;
  union Variant {
    uint8_t none = 0;
    VRCT::ClearBackground a;
    VRCT::DrawTexture b;
    VRCT::DrawText c;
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
  static VRC draw_text_cmd(Texture *dstTexture, VRCT::DrawText var) {
    return VRC(dstTexture, Type::DrawText, Variant{.c = var});
  };
};