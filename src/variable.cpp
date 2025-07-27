#include "ioilib/types.hpp"
#include <cstdint>

#define VAR_FUNC_GEN(tyname, unname, ty)                                       \
  Variable Variable::operator=(ty val) { return Variable(val); };              \
  Variable::Variable(ty val) {                                                 \
    mType = tyname;                                                            \
    unname = val;                                                              \
  };

VAR_FUNC_GEN(Variable::Type::I8, mUnion.i8, int8_t)
VAR_FUNC_GEN(Variable::Type::U8, mUnion.u8, uint8_t)
VAR_FUNC_GEN(Variable::Type::I16, mUnion.i16, int16_t)
VAR_FUNC_GEN(Variable::Type::U16, mUnion.u16, uint16_t)
VAR_FUNC_GEN(Variable::Type::I32, mUnion.i32, int32_t)
VAR_FUNC_GEN(Variable::Type::U32, mUnion.u32, uint32_t)
VAR_FUNC_GEN(Variable::Type::F32, mUnion.f32, float)
VAR_FUNC_GEN(Variable::Type::F64, mUnion.f64, double)
VAR_FUNC_GEN(Variable::Type::F80, mUnion.f80, long double)
VAR_FUNC_GEN(Variable::Type::Char, mUnion._char, char)
VAR_FUNC_GEN(Variable::Type::CharArray, mUnion.char_array, char *)
VAR_FUNC_GEN(Variable::Type::ConstCharArray, mUnion.const_char_array,
             const char *)
VAR_FUNC_GEN(Variable::Type::Vec2, mUnion.vec2, Vec2)
VAR_FUNC_GEN(Variable::Type::Vec3, mUnion.vec3, Vec3)
VAR_FUNC_GEN(Variable::Type::Vec4, mUnion.vec4, Vec4)
VAR_FUNC_GEN(Variable::Type::Color, mUnion.color, Color)
VAR_FUNC_GEN(Variable::Type::Rectangle, mUnion.rectangle, Rectangle)
VAR_FUNC_GEN(Variable::Type::ImageFormat, mUnion.image_format, ImageFormat)
VAR_FUNC_GEN(Variable::Type::TextureFilter, mUnion.texture_filter,
             TextureFilter)
VAR_FUNC_GEN(Variable::Type::TextureWrap, mUnion.texture_wrap, TextureWrap)
VAR_FUNC_GEN(Variable::Type::Texture, mUnion.texture, Texture *)
VAR_FUNC_GEN(Variable::Type::Shader, mUnion.shader, Shader *)
VAR_FUNC_GEN(Variable::Type::KeyboardKey, mUnion.keyboard_key, KeyboardKey)
VAR_FUNC_GEN(Variable::Type::MouseButton, mUnion.mouse_button, MouseButton)
VAR_FUNC_GEN(Variable::Type::MouseCursor, mUnion.mouse_cursor, MouseCursor)
VAR_FUNC_GEN(Variable::Type::BlendMode, mUnion.blend_mode, BlendMode)
VAR_FUNC_GEN(Variable::Type::GamepadButton, mUnion.gamepad_button,
             GamepadButton)
VAR_FUNC_GEN(Variable::Type::GamepadAxis, mUnion.gamepad_axis, GamepadAxis)
VAR_FUNC_GEN(Variable::Type::FontMetrics, mUnion.font_metrics, FontMetrics)
VAR_FUNC_GEN(Variable::Type::GlyphMetrics, mUnion.glyph_metrics, GlyphMetrics)