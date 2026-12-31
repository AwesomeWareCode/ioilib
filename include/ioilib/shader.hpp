#pragma once

#include "ioilib/gamepad.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <string>

// Union class representing many the engine's types, + basic C types.
class Variable {
public:
  enum class Type : uint8_t {
    None,
    I8,
    U8,
    I16,
    U16,
    I32,
    U32,
    F32,
    F64,
    Char,
    Vec2,
    Vec3,
    Vec4,
    Color,
    Rectangle,
    ImageFormat,
    TextureFilter,
    TextureWrap,
    Texture,
    KeyboardKey,
    MouseButton,
    MouseCursor,
    GamepadButton,
    GamepadAxis,
  };
  union Value {
    int8_t *i8;
    uint8_t *u8;
    int16_t *i16;
    uint16_t *u16;
    int32_t *i32;
    uint32_t *u32;
    float *f32;
    double *f64;
    char *_char;
    Vec2 *vec2;
    Vec3 *vec3;
    Vec4 *vec4;
    Color *color;
    Rectangle *rectangle;
    ImageFormat *image_format;
    TextureFilter *texture_filter;
    TextureWrap *texture_wrap;
    Texture **texture;
    KeyboardKey *keyboard_key;
    MouseButton *mouse_button;
    MouseCursor *mouse_cursor;
    GamepadButton *gamepad_button;
    GamepadAxis *gamepad_axis;

    // this is so the stuff above doesn't break. this should always go unused
    // lmao.
    Value() { memset(this, 0, sizeof(Value)); }
  };

private:
  Type mType;
  Value mValue;

public:
  IOILIB_EXPORT Variable() {
    this->mType = Type::None;
    this->mValue.u32 = 0;
  }

  IOILIB_EXPORT Type type() { return mType; }
  IOILIB_EXPORT Value value() { return mValue; }
  IOILIB_EXPORT size_t size() {
    switch (this->type()) {
    case Variable::Type::I8:
      return sizeof(int8_t);
    case Variable::Type::U8:
      return sizeof(uint8_t);
    case Variable::Type::I16:
      return sizeof(int16_t);
    case Variable::Type::U16:
      return sizeof(uint16_t);
    case Variable::Type::I32:
      return sizeof(int32_t);
    case Variable::Type::U32:
      return sizeof(uint32_t);
    case Variable::Type::F32:
      return sizeof(float);
    case Variable::Type::F64:
      return sizeof(double);
    case Variable::Type::Char:
      return sizeof(char);
    case Variable::Type::Vec2:
      return sizeof(Vec2);
    case Variable::Type::Vec3:
      return sizeof(Vec3);
    case Variable::Type::Vec4:
    case Variable::Type::Color:
    case Variable::Type::Rectangle:
      return sizeof(Vec4);
    case Variable::Type::ImageFormat:
    case Variable::Type::TextureFilter:
    case Variable::Type::TextureWrap:
    case Variable::Type::Texture:
    case Variable::Type::KeyboardKey:
    case Variable::Type::MouseButton:
    case Variable::Type::MouseCursor:
    case Variable::Type::GamepadButton:
    case Variable::Type::GamepadAxis:
      return sizeof(uint8_t);
    default:
      return 0;
    };
  }

  Variable operator=(int8_t *);
  Variable operator=(uint8_t *);
  Variable operator=(int16_t *);
  Variable operator=(uint16_t *);
  Variable operator=(int32_t *);
  Variable operator=(uint32_t *);
  Variable operator=(float *);
  Variable operator=(double *);
  Variable operator=(char *);
  Variable operator=(Vec2 *);
  Variable operator=(Vec3 *);
  Variable operator=(Vec4 *);
  Variable operator=(Color *);
  Variable operator=(Rectangle *);
  Variable operator=(ImageFormat *);
  Variable operator=(TextureFilter *);
  Variable operator=(TextureWrap *);
  Variable operator=(Texture **);
  Variable operator=(KeyboardKey *);
  Variable operator=(MouseButton *);
  Variable operator=(MouseCursor *);
  Variable operator=(GamepadButton *);
  Variable operator=(GamepadAxis *);

  IOILIB_EXPORT Variable(int8_t *);
  IOILIB_EXPORT Variable(uint8_t *);
  IOILIB_EXPORT Variable(int16_t *);
  IOILIB_EXPORT Variable(uint16_t *);
  IOILIB_EXPORT Variable(int32_t *);
  IOILIB_EXPORT Variable(uint32_t *);
  IOILIB_EXPORT Variable(float *);
  IOILIB_EXPORT Variable(double *);
  IOILIB_EXPORT Variable(char *);
  IOILIB_EXPORT Variable(Vec2 *);
  IOILIB_EXPORT Variable(Vec3 *);
  IOILIB_EXPORT Variable(Vec4 *);
  IOILIB_EXPORT Variable(Color *);
  IOILIB_EXPORT Variable(Rectangle *);
  IOILIB_EXPORT Variable(ImageFormat *);
  IOILIB_EXPORT Variable(TextureFilter *);
  IOILIB_EXPORT Variable(TextureWrap *);
  IOILIB_EXPORT Variable(Texture **);
  IOILIB_EXPORT Variable(KeyboardKey *);
  IOILIB_EXPORT Variable(MouseButton *);
  IOILIB_EXPORT Variable(MouseCursor *);
  IOILIB_EXPORT Variable(GamepadButton *);
  IOILIB_EXPORT Variable(GamepadAxis *);

  friend class VulkanShader;
  friend class UniformBuffer;
};

class ShaderBuilder {
  std::string mVertShader = "";
  std::string mFragShader = "";
  std::vector<Variable> mVariables;

  friend class VulkanRenderer;
  friend class GLRenderer;
  friend class WGPURenderer;

public:
  IOILIB_EXPORT ShaderBuilder();
  IOILIB_EXPORT ShaderBuilder &vert_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &frag_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &variable(Variable value);

  IOILIB_EXPORT Shader *build(Renderer *renderer);
};

// Shader
class Shader {
public:
  IOILIB_EXPORT static std::string default_vert();
  IOILIB_EXPORT static std::string default_frag();
};
