#include "ioilib/shader.hpp"
#include <cstdint>

#define VAR_FUNC_GEN(tyname, unname, ty)                                       \
  Variable Variable::operator=(ty *val) { return Variable(val); };             \
  Variable::Variable(ty *val) {                                                \
    mType = tyname;                                                            \
    unname = val;                                                              \
  };

VAR_FUNC_GEN(Variable::Type::I8, mValue.i8, int8_t)
VAR_FUNC_GEN(Variable::Type::U8, mValue.u8, uint8_t)
VAR_FUNC_GEN(Variable::Type::I16, mValue.i16, int16_t)
VAR_FUNC_GEN(Variable::Type::U16, mValue.u16, uint16_t)
VAR_FUNC_GEN(Variable::Type::I32, mValue.i32, int32_t)
VAR_FUNC_GEN(Variable::Type::U32, mValue.u32, uint32_t)
VAR_FUNC_GEN(Variable::Type::F32, mValue.f32, float)
VAR_FUNC_GEN(Variable::Type::F64, mValue.f64, double)
VAR_FUNC_GEN(Variable::Type::Char, mValue._char, char)
VAR_FUNC_GEN(Variable::Type::Vec2, mValue.vec2, Vec2)
VAR_FUNC_GEN(Variable::Type::Vec3, mValue.vec3, Vec3)
VAR_FUNC_GEN(Variable::Type::Vec4, mValue.vec4, Vec4)
VAR_FUNC_GEN(Variable::Type::Color, mValue.color, Color)
VAR_FUNC_GEN(Variable::Type::Rectangle, mValue.rectangle, Rectangle)
VAR_FUNC_GEN(Variable::Type::ImageFormat, mValue.image_format, ImageFormat)
VAR_FUNC_GEN(Variable::Type::TextureFilter, mValue.texture_filter,
             TextureFilter)
VAR_FUNC_GEN(Variable::Type::TextureWrap, mValue.texture_wrap, TextureWrap)
// VAR_FUNC_GEN(Variable::Type::Texture, mValue.texture, Texture *)
VAR_FUNC_GEN(Variable::Type::KeyboardKey, mValue.keyboard_key, KeyboardKey)
VAR_FUNC_GEN(Variable::Type::MouseButton, mValue.mouse_button, MouseButton)
VAR_FUNC_GEN(Variable::Type::MouseCursor, mValue.mouse_cursor, MouseCursor)
VAR_FUNC_GEN(Variable::Type::BlendMode, mValue.blend_mode, BlendMode)
VAR_FUNC_GEN(Variable::Type::GamepadButton, mValue.gamepad_button,
             GamepadButton)
VAR_FUNC_GEN(Variable::Type::GamepadAxis, mValue.gamepad_axis, GamepadAxis)
