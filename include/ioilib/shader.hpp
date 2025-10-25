#include "ioilib/gamepad.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <string>
#include <unordered_map>

// Union class representing all the engine's types, + basic C types.
// This is used in place of function overloading within the engine, both for
// better FFI compatibility, and because function overloading makes me want to
// shrivel up.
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
    // Texture,
    KeyboardKey,
    MouseButton,
    MouseCursor,
    BlendMode,
    GamepadButton,
    GamepadAxis,
  };
  union Value {
    int8_t i8;
    uint8_t u8;
    int16_t i16;
    uint16_t u16;
    int32_t i32;
    uint32_t u32;
    float f32;
    double f64;
    char _char;
    Vec2 vec2;
    Vec3 vec3;
    Vec4 vec4;
    Color color;
    Rectangle rectangle;
    ImageFormat image_format;
    TextureFilter texture_filter;
    TextureWrap texture_wrap;
    // Texture *texture;
    KeyboardKey keyboard_key;
    MouseButton mouse_button;
    MouseCursor mouse_cursor;
    BlendMode blend_mode;
    GamepadButton gamepad_button;
    GamepadAxis gamepad_axis;

    // this is so the stuff above doesn't break. this should always go unused
    // lmao.
    Value() { memset(this, 0, sizeof(Value)); }
  };

private:
  Type mType;
  Value mValue;

public:
  Variable() {
    this->mType = Type::None;
    this->mValue.u32 = 0;
  }

  Type type() { return mType; }
  Value value() { return mValue; }

  Variable operator=(int8_t);
  Variable operator=(uint8_t);
  Variable operator=(int16_t);
  Variable operator=(uint16_t);
  Variable operator=(int32_t);
  Variable operator=(uint32_t);
  Variable operator=(float);
  Variable operator=(double);
  // Variable operator=(long double);
  Variable operator=(char);
  Variable operator=(Vec2);
  Variable operator=(Vec3);
  Variable operator=(Vec4);
  Variable operator=(Color);
  Variable operator=(Rectangle);
  Variable operator=(ImageFormat);
  Variable operator=(TextureFilter);
  Variable operator=(TextureWrap);
  // Variable operator=(Texture *);
  Variable operator=(KeyboardKey);
  Variable operator=(MouseButton);
  Variable operator=(MouseCursor);
  Variable operator=(BlendMode);
  Variable operator=(GamepadButton);
  Variable operator=(GamepadAxis);

  Variable(int8_t);
  Variable(uint8_t);
  Variable(int16_t);
  Variable(uint16_t);
  Variable(int32_t);
  Variable(uint32_t);
  Variable(float);
  Variable(double);
  // Variable(long double);
  Variable(char);
  Variable(Vec2);
  Variable(Vec3);
  Variable(Vec4);
  Variable(Color);
  Variable(Rectangle);
  Variable(ImageFormat);
  Variable(TextureFilter);
  Variable(TextureWrap);
  // Variable(Texture *);
  Variable(KeyboardKey);
  Variable(MouseButton);
  Variable(MouseCursor);
  Variable(BlendMode);
  Variable(GamepadButton);
  Variable(GamepadAxis);
};

class ShaderBuilder {
  std::string mVertShader;
  std::string mFragShader;
  std::unordered_map<std::string, Variable> mVariables;

  friend class VulkanRenderer;
  friend class VulkanShader;

public:
  IOILIB_EXPORT ShaderBuilder();
  IOILIB_EXPORT ShaderBuilder &vert_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &frag_shader(std::string);
  IOILIB_EXPORT ShaderBuilder &variable(std::string key, Variable value);

  IOILIB_EXPORT Shader *build(Renderer *renderer);
};

// Shader
class Shader {
public:
  // Get the Shader location corresponding to a certain name.
  int get_location(std::string attribName);
  void set_value(int loc, Vec2 vec);
};
