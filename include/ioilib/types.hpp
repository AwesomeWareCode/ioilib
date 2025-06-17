#pragma once

// Vector2, 2 components
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class Vec2 {
public:
  float x; // Vector x component
  float y; // Vector y component
  Vec2(float x, float y) : x(x), y(y) {};

#if __cplusplus >= 202002L
  auto operator<=>(const Vec2 &) const = default;
#endif
};

// Vector3, 3 components
class Vec3 {
public:
  float x; // Vector x component
  float y; // Vector y component
  float z; // Vector z component
  Vec3(float x, float y, float z) : x(x), y(y), z(z) {};

#if __cplusplus >= 202002L
  auto operator<=>(const Vec3 &) const = default;
#endif
};

// Vector4, 4 components
class Vec4 {
public:
  float x; // Vector x component
  float y; // Vector y component
  float z; // Vector z component
  float w; // Vector w component
  Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {};

#if __cplusplus >= 202002L
  auto operator<=>(const Vec4 &) const = default;
#endif
};

// Quaternion, 4 components (Vector4 alias)
typedef Vec4 quaternion;

// Color, 4 components, R8G8B8A8 (32bit)
class Color {
  Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}

public:
  int r; // red value
  int g; // green value
  int b; // blue value
  int a; // alpha value

  static Color from_rgb(int r, int g, int b, int a) {
    return Color(r, g, b, a);
  };
  // static Color from_normalized(Vec4 normalized);
  // static Color from_hsv(float hue, float saturation, float value);

  // bool is_equal(Color col2);
  // Color fade(float alpha);
  // int to_int();
  // Vec4 normalize();
  // Vec3 to_hsv();
  // Color tint(Color tint);
  // Color brightness(float factor);
  // Color contrast(float contrast);
  // Color alpha(float alpha);
  // Color alpha_blend(Color dst, Color tint);
  // Color lerp(Color rhs, float factor);
  // Color get_Color(unsigned int hexValue);

  // credit to raylib for existing for me to steal these rgb constants from
  static const inline Color lightgray() {
    return Color::from_rgb(200, 200, 200, 255);
  }
  static const inline Color gray() {
    return Color::from_rgb(130, 130, 130, 255);
  }
  static const inline Color darkgray() {
    return Color::from_rgb(80, 80, 80, 255);
  }
  static const inline Color yellow() {
    return Color::from_rgb(253, 249, 0, 255);
  }
  static const inline Color gold() { return Color::from_rgb(255, 203, 0, 255); }
  static const inline Color orange() {
    return Color::from_rgb(255, 161, 0, 255);
  }
  static const inline Color pink() {
    return Color::from_rgb(255, 109, 194, 255);
  }
  static const inline Color red() { return Color::from_rgb(230, 41, 55, 255); }
  static const inline Color maroon() {
    return Color::from_rgb(190, 33, 55, 255);
  }
  static const inline Color green() { return Color::from_rgb(0, 228, 48, 255); }
  static const inline Color lime() { return Color::from_rgb(0, 158, 47, 255); }
  static const inline Color darkgreen() {
    return Color::from_rgb(0, 117, 44, 255);
  }
  static const inline Color skyblue() {
    return Color::from_rgb(102, 191, 255, 255);
  }
  static const inline Color blue() { return Color::from_rgb(0, 121, 241, 255); }
  static const inline Color darkblue() {
    return Color::from_rgb(0, 82, 172, 255);
  }
  static const inline Color purple() {
    return Color::from_rgb(200, 122, 255, 255);
  }
  static const inline Color violet() {
    return Color::from_rgb(135, 60, 190, 255);
  }
  static const inline Color darkpurple() {
    return Color::from_rgb(112, 31, 126, 255);
  }
  static const inline Color beige() {
    return Color::from_rgb(211, 176, 131, 255);
  }
  static const inline Color brown() {
    return Color::from_rgb(127, 106, 79, 255);
  }
  static const inline Color darkbrown() {
    return Color::from_rgb(76, 63, 47, 255);
  }
  static const inline Color white() {
    return Color::from_rgb(255, 255, 255, 255);
  }
  static const inline Color black() { return Color::from_rgb(0, 0, 0, 255); }
  static const inline Color transparent() {
    return Color::from_rgb(0, 0, 0, 0);
  }
  static const inline Color magenta() {
    return Color::from_rgb(255, 0, 255, 255);
  }

#if __cplusplus >= 202002L
  auto operator<=>(const Color &) const = default;
#endif
};

// Rectangle, 4 components
class Rectangle {
public:
  float x;      // Rectangle top-left corner position x
  float y;      // Rectangle top-left corner position y
  float width;  // Rectangle width
  float height; // Rectangle height
  Rectangle(float x, float y, float width, float height)
      : x(x), y(y), width(width), height(height) {};

#if __cplusplus >= 202002L
  auto operator<=>(const Rectangle &) const = default;
#endif
};

// Pixel formats
// enum class PixelFormat {
//   R4G4_UNORM_PACK8 = 1,
//   R4G4B4A4_UNORM_PACK16 = 2,
//   B4G4R4A4_UNORM_PACK16 = 3,
//   R5G6B5_UNORM_PACK16 = 4,
//   B5G6R5_UNORM_PACK16 = 5,
//   R5G5B5A1_UNORM_PACK16 = 6,
//   B5G5R5A1_UNORM_PACK16 = 7,
//   A1R5G5B5_UNORM_PACK16 = 8,
//   R8_UNORM = 9,
//   R8_SNORM = 10,
//   R8_USCALED = 11,
//   R8_SSCALED = 12,
//   R8_UINT = 13,
//   R8_SINT = 14,
//   R8_SRGB = 15,
//   R8G8_UNORM = 16,
//   R8G8_SNORM = 17,
//   R8G8_USCALED = 18,
//   R8G8_SSCALED = 19,
//   R8G8_UINT = 20,
//   R8G8_SINT = 21,
//   R8G8_SRGB = 22,
//   R8G8B8_UNORM = 23,
//   R8G8B8_SNORM = 24,
//   R8G8B8_USCALED = 25,
//   R8G8B8_SSCALED = 26,
//   R8G8B8_UINT = 27,
//   R8G8B8_SINT = 28,
//   R8G8B8_SRGB = 29,
//   B8G8R8_UNORM = 30,
//   B8G8R8_SNORM = 31,
//   B8G8R8_USCALED = 32,
//   B8G8R8_SSCALED = 33,
//   B8G8R8_UINT = 34,
//   B8G8R8_SINT = 35,
//   B8G8R8_SRGB = 36,
//   R8G8B8A8_UNORM = 37,
//   R8G8B8A8_SNORM = 38,
//   R8G8B8A8_USCALED = 39,
//   R8G8B8A8_SSCALED = 40,
//   R8G8B8A8_UINT = 41,
//   R8G8B8A8_SINT = 42,
//   R8G8B8A8_SRGB = 43,
//   B8G8R8A8_UNORM = 44,
//   B8G8R8A8_SNORM = 45,
//   B8G8R8A8_USCALED = 46,
//   B8G8R8A8_SSCALED = 47,
//   B8G8R8A8_UINT = 48,
//   B8G8R8A8_SINT = 49,
//   B8G8R8A8_SRGB = 50,
//   A8B8G8R8_UNORM_PACK32 = 51,
//   A8B8G8R8_SNORM_PACK32 = 52,
//   A8B8G8R8_USCALED_PACK32 = 53,
//   A8B8G8R8_SSCALED_PACK32 = 54,
//   A8B8G8R8_UINT_PACK32 = 55,
//   A8B8G8R8_SINT_PACK32 = 56,
//   A8B8G8R8_SRGB_PACK32 = 57,
//   A2R10G10B10_UNORM_PACK32 = 58,
//   A2R10G10B10_SNORM_PACK32 = 59,
//   A2R10G10B10_USCALED_PACK32 = 60,
//   A2R10G10B10_SSCALED_PACK32 = 61,
//   A2R10G10B10_UINT_PACK32 = 62,
//   A2R10G10B10_SINT_PACK32 = 63,
//   A2B10G10R10_UNORM_PACK32 = 64,
//   A2B10G10R10_SNORM_PACK32 = 65,
//   A2B10G10R10_USCALED_PACK32 = 66,
//   A2B10G10R10_SSCALED_PACK32 = 67,
//   A2B10G10R10_UINT_PACK32 = 68,
//   A2B10G10R10_SINT_PACK32 = 69,
//   R16_UNORM = 70,
//   R16_SNORM = 71,
//   R16_USCALED = 72,
//   R16_SSCALED = 73,
//   R16_UINT = 74,
//   R16_SINT = 75,
//   R16_SFLOAT = 76,
//   R16G16_UNORM = 77,
//   R16G16_SNORM = 78,
//   R16G16_USCALED = 79,
//   R16G16_SSCALED = 80,
//   R16G16_UINT = 81,
//   R16G16_SINT = 82,
//   R16G16_SFLOAT = 83,
//   R16G16B16_UNORM = 84,
//   R16G16B16_SNORM = 85,
//   R16G16B16_USCALED = 86,
//   R16G16B16_SSCALED = 87,
//   R16G16B16_UINT = 88,
//   R16G16B16_SINT = 89,
//   R16G16B16_SFLOAT = 90,
//   R16G16B16A16_UNORM = 91,
//   R16G16B16A16_SNORM = 92,
//   R16G16B16A16_USCALED = 93,
//   R16G16B16A16_SSCALED = 94,
//   R16G16B16A16_UINT = 95,
//   R16G16B16A16_SINT = 96,
//   R16G16B16A16_SFLOAT = 97,
//   R32_UINT = 98,
//   R32_SINT = 99,
//   R32_SFLOAT = 100,
//   R32G32_UINT = 101,
//   R32G32_SINT = 102,
//   R32G32_SFLOAT = 103,
//   R32G32B32_UINT = 104,
//   R32G32B32_SINT = 105,
//   R32G32B32_SFLOAT = 106,
//   R32G32B32A32_UINT = 107,
//   R32G32B32A32_SINT = 108,
//   R32G32B32A32_SFLOAT = 109,
//   R64_UINT = 110,
//   R64_SINT = 111,
//   R64_SFLOAT = 112,
//   R64G64_UINT = 113,
//   R64G64_SINT = 114,
//   R64G64_SFLOAT = 115,
//   R64G64B64_UINT = 116,
//   R64G64B64_SINT = 117,
//   R64G64B64_SFLOAT = 118,
//   R64G64B64A64_UINT = 119,
//   R64G64B64A64_SINT = 120,
//   R64G64B64A64_SFLOAT = 121,
//   B10G11R11_UFLOAT_PACK32 = 122,
//   E5B9G9R9_UFLOAT_PACK32 = 123,
//   D16_UNORM = 124,
//   X8_D24_UNORM_PACK32 = 125,
//   D32_SFLOAT = 126,
//   S8_UINT = 127,
//   D16_UNORM_S8_UINT = 128,
//   D24_UNORM_S8_UINT = 129,
//   D32_SFLOAT_S8_UINT = 130,
//   BC1_RGB_UNORM_BLOCK = 131,
//   BC1_RGB_SRGB_BLOCK = 132,
//   BC1_RGBA_UNORM_BLOCK = 133,
//   BC1_RGBA_SRGB_BLOCK = 134,
//   BC2_UNORM_BLOCK = 135,
//   BC2_SRGB_BLOCK = 136,
//   BC3_UNORM_BLOCK = 137,
//   BC3_SRGB_BLOCK = 138,
//   BC4_UNORM_BLOCK = 139,
//   BC4_SNORM_BLOCK = 140,
//   BC5_UNORM_BLOCK = 141,
//   BC5_SNORM_BLOCK = 142,
//   BC6H_UFLOAT_BLOCK = 143,
//   BC6H_SFLOAT_BLOCK = 144,
//   BC7_UNORM_BLOCK = 145,
//   BC7_SRGB_BLOCK = 146,
//   ETC2_R8G8B8_UNORM_BLOCK = 147,
//   ETC2_R8G8B8_SRGB_BLOCK = 148,
//   ETC2_R8G8B8A1_UNORM_BLOCK = 149,
//   ETC2_R8G8B8A1_SRGB_BLOCK = 150,
//   ETC2_R8G8B8A8_UNORM_BLOCK = 151,
//   ETC2_R8G8B8A8_SRGB_BLOCK = 152,
//   EAC_R11_UNORM_BLOCK = 153,
//   EAC_R11_SNORM_BLOCK = 154,
//   EAC_R11G11_UNORM_BLOCK = 155,
//   EAC_R11G11_SNORM_BLOCK = 156,
//   ASTC_4x4_UNORM_BLOCK = 157,
//   ASTC_4x4_SRGB_BLOCK = 158,
//   ASTC_5x4_UNORM_BLOCK = 159,
//   ASTC_5x4_SRGB_BLOCK = 160,
//   ASTC_5x5_UNORM_BLOCK = 161,
//   ASTC_5x5_SRGB_BLOCK = 162,
//   ASTC_6x5_UNORM_BLOCK = 163,
//   ASTC_6x5_SRGB_BLOCK = 164,
//   ASTC_6x6_UNORM_BLOCK = 165,
//   ASTC_6x6_SRGB_BLOCK = 166,
//   ASTC_8x5_UNORM_BLOCK = 167,
//   ASTC_8x5_SRGB_BLOCK = 168,
//   ASTC_8x6_UNORM_BLOCK = 169,
//   ASTC_8x6_SRGB_BLOCK = 170,
//   ASTC_8x8_UNORM_BLOCK = 171,
//   ASTC_8x8_SRGB_BLOCK = 172,
//   ASTC_10x5_UNORM_BLOCK = 173,
//   ASTC_10x5_SRGB_BLOCK = 174,
//   ASTC_10x6_UNORM_BLOCK = 175,
//   ASTC_10x6_SRGB_BLOCK = 176,
//   ASTC_10x8_UNORM_BLOCK = 177,
//   ASTC_10x8_SRGB_BLOCK = 178,
//   ASTC_10x10_UNORM_BLOCK = 179,
//   ASTC_10x10_SRGB_BLOCK = 180,
//   ASTC_12x10_UNORM_BLOCK = 181,
//   ASTC_12x10_SRGB_BLOCK = 182,
//   ASTC_12x12_UNORM_BLOCK = 183,
//   ASTC_12x12_SRGB_BLOCK = 184,
//   G8B8G8R8_422_UNORM = 1000156000,
//   B8G8R8G8_422_UNORM = 1000156001,
//   G8_B8_R8_3PLANE_420_UNORM = 1000156002,
//   G8_B8R8_2PLANE_420_UNORM = 1000156003,
//   G8_B8_R8_3PLANE_422_UNORM = 1000156004,
//   G8_B8R8_2PLANE_422_UNORM = 1000156005,
//   G8_B8_R8_3PLANE_444_UNORM = 1000156006,
//   R10X6_UNORM_PACK16 = 1000156007,
//   R10X6G10X6_UNORM_2PACK16 = 1000156008,
//   R10X6G10X6B10X6A10X6_UNORM_4PACK16 = 1000156009,
//   G10X6B10X6G10X6R10X6_422_UNORM_4PACK16 = 1000156010,
//   B10X6G10X6R10X6G10X6_422_UNORM_4PACK16 = 1000156011,
//   G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16 = 1000156012,
//   G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16 = 1000156013,
//   G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16 = 1000156014,
//   G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16 = 1000156015,
//   G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16 = 1000156016,
//   R12X4_UNORM_PACK16 = 1000156017,
//   R12X4G12X4_UNORM_2PACK16 = 1000156018,
//   R12X4G12X4B12X4A12X4_UNORM_4PACK16 = 1000156019,
//   G12X4B12X4G12X4R12X4_422_UNORM_4PACK16 = 1000156020,
//   B12X4G12X4R12X4G12X4_422_UNORM_4PACK16 = 1000156021,
//   G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16 = 1000156022,
//   G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16 = 1000156023,
//   G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16 = 1000156024,
//   G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16 = 1000156025,
//   G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16 = 1000156026,
//   G16B16G16R16_422_UNORM = 1000156027,
//   B16G16R16G16_422_UNORM = 1000156028,
//   G16_B16_R16_3PLANE_420_UNORM = 1000156029,
//   G16_B16R16_2PLANE_420_UNORM = 1000156030,
//   G16_B16_R16_3PLANE_422_UNORM = 1000156031,
//   G16_B16R16_2PLANE_422_UNORM = 1000156032,
//   G16_B16_R16_3PLANE_444_UNORM = 1000156033,
//   G8_B8R8_2PLANE_444_UNORM = 1000330000,
//   G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16 = 1000330001,
//   G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16 = 1000330002,
//   G16_B16R16_2PLANE_444_UNORM = 1000330003,
//   A4R4G4B4_UNORM_PACK16 = 1000340000,
//   A4B4G4R4_UNORM_PACK16 = 1000340001,
//   ASTC_4x4_SFLOAT_BLOCK = 1000066000,
//   ASTC_5x4_SFLOAT_BLOCK = 1000066001,
//   ASTC_5x5_SFLOAT_BLOCK = 1000066002,
//   ASTC_6x5_SFLOAT_BLOCK = 1000066003,
//   ASTC_6x6_SFLOAT_BLOCK = 1000066004,
//   ASTC_8x5_SFLOAT_BLOCK = 1000066005,
//   ASTC_8x6_SFLOAT_BLOCK = 1000066006,
//   ASTC_8x8_SFLOAT_BLOCK = 1000066007,
//   ASTC_10x5_SFLOAT_BLOCK = 1000066008,
//   ASTC_10x6_SFLOAT_BLOCK = 1000066009,
//   ASTC_10x8_SFLOAT_BLOCK = 1000066010,
//   ASTC_10x10_SFLOAT_BLOCK = 1000066011,
//   ASTC_12x10_SFLOAT_BLOCK = 1000066012,
//   ASTC_12x12_SFLOAT_BLOCK = 1000066013,
//   A1B5G5R5_UNORM_PACK16 = 1000470000,
//   A8_UNORM = 1000470001,
//   PVRTC1_2BPP_UNORM_BLOCK_IMG = 1000054000,
//   PVRTC1_4BPP_UNORM_BLOCK_IMG = 1000054001,
//   PVRTC2_2BPP_UNORM_BLOCK_IMG = 1000054002,
//   PVRTC2_4BPP_UNORM_BLOCK_IMG = 1000054003,
//   PVRTC1_2BPP_SRGB_BLOCK_IMG = 1000054004,
//   PVRTC1_4BPP_SRGB_BLOCK_IMG = 1000054005,
//   PVRTC2_2BPP_SRGB_BLOCK_IMG = 1000054006,
//   PVRTC2_4BPP_SRGB_BLOCK_IMG = 1000054007,
//   R16G16_SFIXED5_NV = 1000464000,
//   ASTC_4x4_SFLOAT_BLOCK_EXT = ASTC_4x4_SFLOAT_BLOCK,
//   ASTC_5x4_SFLOAT_BLOCK_EXT = ASTC_5x4_SFLOAT_BLOCK,
//   ASTC_5x5_SFLOAT_BLOCK_EXT = ASTC_5x5_SFLOAT_BLOCK,
//   ASTC_6x5_SFLOAT_BLOCK_EXT = ASTC_6x5_SFLOAT_BLOCK,
//   ASTC_6x6_SFLOAT_BLOCK_EXT = ASTC_6x6_SFLOAT_BLOCK,
//   ASTC_8x5_SFLOAT_BLOCK_EXT = ASTC_8x5_SFLOAT_BLOCK,
//   ASTC_8x6_SFLOAT_BLOCK_EXT = ASTC_8x6_SFLOAT_BLOCK,
//   ASTC_8x8_SFLOAT_BLOCK_EXT = ASTC_8x8_SFLOAT_BLOCK,
//   ASTC_10x5_SFLOAT_BLOCK_EXT = ASTC_10x5_SFLOAT_BLOCK,
//   ASTC_10x6_SFLOAT_BLOCK_EXT = ASTC_10x6_SFLOAT_BLOCK,
//   ASTC_10x8_SFLOAT_BLOCK_EXT = ASTC_10x8_SFLOAT_BLOCK,
//   ASTC_10x10_SFLOAT_BLOCK_EXT = ASTC_10x10_SFLOAT_BLOCK,
//   ASTC_12x10_SFLOAT_BLOCK_EXT = ASTC_12x10_SFLOAT_BLOCK,
//   ASTC_12x12_SFLOAT_BLOCK_EXT = ASTC_12x12_SFLOAT_BLOCK,
//   G8B8G8R8_422_UNORM_KHR = G8B8G8R8_422_UNORM,
//   B8G8R8G8_422_UNORM_KHR = B8G8R8G8_422_UNORM,
//   G8_B8_R8_3PLANE_420_UNORM_KHR = G8_B8_R8_3PLANE_420_UNORM,
//   G8_B8R8_2PLANE_420_UNORM_KHR = G8_B8R8_2PLANE_420_UNORM,
//   G8_B8_R8_3PLANE_422_UNORM_KHR = G8_B8_R8_3PLANE_422_UNORM,
//   G8_B8R8_2PLANE_422_UNORM_KHR = G8_B8R8_2PLANE_422_UNORM,
//   G8_B8_R8_3PLANE_444_UNORM_KHR = G8_B8_R8_3PLANE_444_UNORM,
//   R10X6_UNORM_PACK16_KHR = R10X6_UNORM_PACK16,
//   R10X6G10X6_UNORM_2PACK16_KHR = R10X6G10X6_UNORM_2PACK16,
//   R10X6G10X6B10X6A10X6_UNORM_4PACK16_KHR =
//   R10X6G10X6B10X6A10X6_UNORM_4PACK16,
//   G10X6B10X6G10X6R10X6_422_UNORM_4PACK16_KHR =
//       G10X6B10X6G10X6R10X6_422_UNORM_4PACK16,
//   B10X6G10X6R10X6G10X6_422_UNORM_4PACK16_KHR =
//       B10X6G10X6R10X6G10X6_422_UNORM_4PACK16,
//   G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16_KHR =
//       G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16,
//   G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16_KHR =
//       G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16,
//   G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16_KHR =
//       G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16,
//   G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16_KHR =
//       G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16,
//   G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16_KHR =
//       G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16,
//   R12X4_UNORM_PACK16_KHR = R12X4_UNORM_PACK16,
//   R12X4G12X4_UNORM_2PACK16_KHR = R12X4G12X4_UNORM_2PACK16,
//   R12X4G12X4B12X4A12X4_UNORM_4PACK16_KHR =
//   R12X4G12X4B12X4A12X4_UNORM_4PACK16,
//   G12X4B12X4G12X4R12X4_422_UNORM_4PACK16_KHR =
//       G12X4B12X4G12X4R12X4_422_UNORM_4PACK16,
//   B12X4G12X4R12X4G12X4_422_UNORM_4PACK16_KHR =
//       B12X4G12X4R12X4G12X4_422_UNORM_4PACK16,
//   G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16_KHR =
//       G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16,
//   G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16_KHR =
//       G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16,
//   G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16_KHR =
//       G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16,
//   G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16_KHR =
//       G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16,
//   G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16_KHR =
//       G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16,
//   G16B16G16R16_422_UNORM_KHR = G16B16G16R16_422_UNORM,
//   B16G16R16G16_422_UNORM_KHR = B16G16R16G16_422_UNORM,
//   G16_B16_R16_3PLANE_420_UNORM_KHR = G16_B16_R16_3PLANE_420_UNORM,
//   G16_B16R16_2PLANE_420_UNORM_KHR = G16_B16R16_2PLANE_420_UNORM,
//   G16_B16_R16_3PLANE_422_UNORM_KHR = G16_B16_R16_3PLANE_422_UNORM,
//   G16_B16R16_2PLANE_422_UNORM_KHR = G16_B16R16_2PLANE_422_UNORM,
//   G16_B16_R16_3PLANE_444_UNORM_KHR = G16_B16_R16_3PLANE_444_UNORM,
//   G8_B8R8_2PLANE_444_UNORM_EXT = G8_B8R8_2PLANE_444_UNORM,
//   G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT =
//       G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16,
//   G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT =
//       G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16,
//   G16_B16R16_2PLANE_444_UNORM_EXT = G16_B16R16_2PLANE_444_UNORM,
//   A4R4G4B4_UNORM_PACK16_EXT = A4R4G4B4_UNORM_PACK16,
//   A4B4G4R4_UNORM_PACK16_EXT = A4B4G4R4_UNORM_PACK16,
//   R16G16_S10_5_NV = R16G16_SFIXED5_NV,
//   A1B5G5R5_UNORM_PACK16_KHR = A1B5G5R5_UNORM_PACK16,
//   A8_UNORM_KHR = A8_UNORM,

// };

// The format of an image being loaded.
enum class ImageFormat {
  Png = 0,
  Jpeg,
  Gif,
  WebP,
  Pnm,
  Tiff,
  Tga,
  Dds,
  Bmp,
  Ico,
  Hdr,
  OpenExr,
  Farbfeld,
  Avif,
  Qoi,
  Pcx,
  Unsupported,
};

// Image, pixel data stored in CPU memory (RAM)
class Image {
  struct ir_image *inner; // transparent struct
  Image() {};

  // All of these are functions that are re-handled below, based on what the
  // template value is
  void *_as_slice(size_t *);
  void *_image_slice(size_t *);
  bool get_sample_u8(uint8_t channel, uint32_t x, uint32_t y, uint8_t *res);
  bool get_sample_u16(uint8_t channel, uint32_t x, uint32_t y, uint16_t *res);
  bool get_sample_f32(uint8_t channel, uint32_t x, uint32_t y, float *res);

public:
  ~Image();

  // Extents, as returned by Image::extents
  struct Extents {
    size_t a;
    size_t b;
    size_t c;
  };

  // Bounds, as returned by Image::bounds
  struct Bounds {
    uint8_t a;
    uint32_t b;
    uint32_t c;
  };

  // Strides, as returned by Image::strides_cwh
  struct Strides {
    size_t a;
    size_t b;
    size_t c;
  };

  /// The width of the represented image.
  uint32_t width();

  /// The height of the represented image.
  uint32_t height();

  /// The number of channels in the color representation of the image.
  uint8_t channels();

  /// Add this to an index to get to the sample in the next channel.
  size_t channel_stride();

  /// Add this to an index to get to the next sample in x-direction.
  size_t width_stride();

  /// Add this to an index to get to the next sample in y-direction.
  size_t height_stride();

  /// The PixelFormat of the image
  // PixelFormat format();

  /// Makes an educated guess about the image format based on the Magic Bytes at
  /// the beginning. TGA is not supported by this function. This is not to be
  /// trusted on the validity of the whole memory block
  static ImageFormat guess_format(std::vector<uint8_t> data);

  /// Open the image located at the path specified. The image’s format is
  /// determined from the path’s file extension.
  static Image from_file(std::string file);

  /// Create a new image from the given byte array.
  static Image from_mem(std::vector<uint8_t> data, ImageFormat fmt);

  /// Creates a blank image with the given dimensions
  static Image blank(int width, int height);

  // Get bounds in the order of coordinate inputs.
  // This function should be used whenever working with image coordinates
  // opposed to buffer coordinates .The only difference compared to extents is
  // the output type.
  Bounds bounds();

  // Get the dimensions (channels, width, height).
  // The interface is optimized for use with strides_cwh instead. The channel
  // extent will be before width and height.
  Extents extents();

  // Check if a buffer of length len is large enough.
  bool fits(size_t len);

  // If there are any samples aliasing each other.
  // If this is not the case, it would always be safe to allow mutable access to
  // two different samples at the same time. Otherwise, this operation would
  // need additional checks. When one dimension overflows usize with its stride
  // we also consider this aliasing.
  bool has_aliased_samples();

  // Check that the pixel and the channel index are in bounds.
  // An in-bound coordinate does not yet guarantee that the corresponding
  // calculation of a buffer index does not overflow. However, if such a buffer
  // large enough to hold all samples actually exists in memory, this property
  // of course follows.
  bool in_bounds(uint8_t channels, uint32_t width, uint32_t height);

  // Resolve the index of a particular sample.
  // returns SIZE_MAX if the index is outside the bounds or does not fit into a
  // usize.
  size_t index(uint8_t channels, uint32_t width, uint32_t height);

  // Get the minimum length of a buffer such that all in-bounds samples have
  // valid indices.
  //
  // This method will allow zero strides, allowing compact representations of
  // monochrome images. To check that no aliasing occurs, try
  // check_alias_invariants. For compact images (no aliasing and no unindexed
  // samples) this is width*height*channels. But for both of the other cases,
  // the reasoning is slightly more involved.
  size_t min_length();

  // Shrink the image to the minimum of current and given extents.
  void shrink_to(uint8_t channels, uint32_t width, uint32_t height);

  // Get the strides for indexing matrix-like [(c, w, h)].
  //
  // For a row-major layout with grouped samples, the result is strictly
  // increasing.
  Strides strides_cwh();

  // View the samples as a slice.
  //
  // The generic given to this function must match the image's pixel format; due
  // to the limitations of pixel formats returned, it will only ever be a
  // uint8_t, a uint16_t, and a float
  //
  // The slice is not limited to the region of the image and not all sample
  // indices are valid indices into this buffer. See image_mut_slice as an
  // alternative.
  std::vector<uint8_t> as_slice();

  // Return the portion of the buffer that holds sample values.
  // This may fail when the coordinates in this image are either out-of-bounds
  // of the underlying buffer or can not be represented. Note that the slice may
  // have holes that do not correspond to any sample in the image represented by
  // it.
  std::vector<uint8_t> image_slice();

  /// Get a reference to a single sample.
  template <typename T>
  std::optional<T> get_sample(uint8_t channel, uint32_t x, uint32_t y) {
    uint8_t *out;
    if (this->get_sample_u8(channel, x, y, out)) {
      return *out;
    } else {
      return {};
    }
  };

  /// Get a reference to a single sample.
  template <uint16_t>
  std::optional<uint16_t> get_sample(uint8_t channel, uint32_t x, uint32_t y) {
    uint16_t *out;
    if (this->get_sample_u16(channel, x, y, out)) {
      return *out;
    } else {
      return {};
    }
  };

  /// Get a reference to a single sample.
#if __cplusplus >= 202002L
  template <float>
  std::optional<float> get_sample(uint8_t channel, uint32_t x, uint32_t y) {
    float *out;
    if (this->get_sample_f32(channel, x, y, out)) {
      return *out;
    } else {
      return {};
    }
  };
#endif
};

// Texture parameters: filter mode
// NOTE 1: Filtering considers mipmaps if available in the texture
// NOTE 2: Filter is accordingly set for minification and magnification
enum class TextureFilter {
  Point,  // No filter, just pixel approximation
  Linear, // Linear filtering
};

// Texture parameters: wrap mode
enum class TextureWrap {
  Repeat = 0,   // Repeats texture in tiled mode
  Clamp,        // Clamps texture to edge pixel in tiled mode
  MirrorRepeat, // Mirrors and repeats the texture in tiled mode
  MirrorClamp   // Mirrors and clamps to border the texture in tiled
                // mode
};

// Shader
class Shader {};

// Texture, tex data stored in GPU memory (VRAM)
class Texture {
public:
  virtual int width() = 0;
  virtual int height() = 0;
  // virtual PixelFormat format() = 0;

  virtual void set_filter(TextureFilter filter) = 0;
  virtual void set_wrap(TextureWrap wrap) = 0;

  /// Set the shader this texture will be drawn with.
  virtual void set_shader(Shader *shader) = 0;

  /// Get the texture's bounding box
  inline Rectangle bounding_box() { return Rectangle(0, 0, width(), height()); }
};

// Keyboard keys (US keyboard layout)
// NOTE: Use GetKeyPressed() to allow redefining
// required keys for alternative layouts
enum class KeyboardKey {
  Null = 0, // Key: NULL, used for no key pressed
  // Alphanumeric keys
  APOSTROPHE = 39,    // Key: '
  COMMA = 44,         // Key: ,
  MINUS = 45,         // Key: -
  PERIOD = 46,        // Key: .
  SLASH = 47,         // Key: /
  ZERO = 48,          // Key: 0
  ONE = 49,           // Key: 1
  TWO = 50,           // Key: 2
  THREE = 51,         // Key: 3
  FOUR = 52,          // Key: 4
  FIVE = 53,          // Key: 5
  SIX = 54,           // Key: 6
  SEVEN = 55,         // Key: 7
  EIGHT = 56,         // Key: 8
  NINE = 57,          // Key: 9
  SEMICOLON = 59,     // Key: ;
  EQUAL = 61,         // Key: =
  A = 65,             // Key: A | a
  B = 66,             // Key: B | b
  C = 67,             // Key: C | c
  D = 68,             // Key: D | d
  E = 69,             // Key: E | e
  F = 70,             // Key: F | f
  G = 71,             // Key: G | g
  H = 72,             // Key: H | h
  I = 73,             // Key: I | i
  J = 74,             // Key: J | j
  K = 75,             // Key: K | k
  L = 76,             // Key: L | l
  M = 77,             // Key: M | m
  N = 78,             // Key: N | n
  O = 79,             // Key: O | o
  P = 80,             // Key: P | p
  Q = 81,             // Key: Q | q
  R = 82,             // Key: R | r
  S = 83,             // Key: S | s
  T = 84,             // Key: T | t
  U = 85,             // Key: U | u
  V = 86,             // Key: V | v
  W = 87,             // Key: W | w
  X = 88,             // Key: X | x
  Y = 89,             // Key: Y | y
  Z = 90,             // Key: Z | z
  LEFT_BRACKET = 91,  // Key: [
  BACKSLASH = 92,     // Key: '\'
  RIGHT_BRACKET = 93, // Key: ]
  GRAVE = 96,         // Key: `
  // Function keys
  SPACE = 32,          // Key: Space
  ESCAPE = 256,        // Key: Esc
  ENTER = 257,         // Key: Enter
  TAB = 258,           // Key: Tab
  BACKSPACE = 259,     // Key: Backspace
  INSERT = 260,        // Key: Ins
  DELETE = 261,        // Key: Del
  RIGHT = 262,         // Key: Cursor right
  LEFT = 263,          // Key: Cursor left
  DOWN = 264,          // Key: Cursor down
  UP = 265,            // Key: Cursor up
  PAGE_UP = 266,       // Key: Page up
  PAGE_DOWN = 267,     // Key: Page down
  HOME = 268,          // Key: Home
  END = 269,           // Key: End
  CAPS_LOCK = 280,     // Key: Caps lock
  SCROLL_LOCK = 281,   // Key: Scroll down
  NUM_LOCK = 282,      // Key: Num lock
  PRINT_SCREEN = 283,  // Key: Print screen
  PAUSE = 284,         // Key: Pause
  F1 = 290,            // Key: F1
  F2 = 291,            // Key: F2
  F3 = 292,            // Key: F3
  F4 = 293,            // Key: F4
  F5 = 294,            // Key: F5
  F6 = 295,            // Key: F6
  F7 = 296,            // Key: F7
  F8 = 297,            // Key: F8
  F9 = 298,            // Key: F9
  F10 = 299,           // Key: F10
  F11 = 300,           // Key: F11
  F12 = 301,           // Key: F12
  LEFT_SHIFT = 340,    // Key: Shift left
  LEFT_CONTROL = 341,  // Key: Control left
  LEFT_ALT = 342,      // Key: Alt left
  LEFT_SUPER = 343,    // Key: Super left
  RIGHT_SHIFT = 344,   // Key: Shift right
  RIGHT_CONTROL = 345, // Key: Control right
  RIGHT_ALT = 346,     // Key: Alt right
  RIGHT_SUPER = 347,   // Key: Super right
  KB_MENU = 348,       // Key: KB menu
  // Keypad keys
  KP_0 = 320,        // Key: Keypad 0
  KP_1 = 321,        // Key: Keypad 1
  KP_2 = 322,        // Key: Keypad 2
  KP_3 = 323,        // Key: Keypad 3
  KP_4 = 324,        // Key: Keypad 4
  KP_5 = 325,        // Key: Keypad 5
  KP_6 = 326,        // Key: Keypad 6
  KP_7 = 327,        // Key: Keypad 7
  KP_8 = 328,        // Key: Keypad 8
  KP_9 = 329,        // Key: Keypad 9
  KP_DECIMAL = 330,  // Key: Keypad .
  KP_DIVIDE = 331,   // Key: Keypad /
  KP_MULTIPLY = 332, // Key: Keypad *
  KP_SUBTRACT = 333, // Key: Keypad -
  KP_ADD = 334,      // Key: Keypad +
  KP_ENTER = 335,    // Key: Keypad Enter
  KP_EQUAL = 336,    // Key: Keypad =
  // Android key buttons
  BACK = 4,        // Key: Android back button
  MENU = 5,        // Key: Android menu button
  VOLUME_UP = 24,  // Key: Android volume up button
  VOLUME_DOWN = 25 // Key: Android volume down button
};

// Mouse buttons
enum class MouseButton {
  LEFT = 0,    // Mouse button left
  RIGHT = 1,   // Mouse button right
  MIDDLE = 2,  // Mouse button middle (pressed wheel)
  SIDE = 3,    // Mouse button side (advanced mouse device)
  EXTRA = 4,   // Mouse button extra (advanced mouse device)
  FORWARD = 5, // Mouse button forward (advanced mouse device)
  BACK = 6,    // Mouse button back (advanced mouse device)
};

// Mouse cursor
enum class MouseCursor {
  DEFAULT = 0,       // Default pointer shape
  ARROW = 1,         // Arrow shape
  IBEAM = 2,         // Text writing cursor shape
  CROSSHAIR = 3,     // Cross shape
  POINTING_HAND = 4, // Pointing hand cursor
  RESIZE_EW = 5,     // Horizontal resize/move arrow shape
  RESIZE_NS = 6,     // Vertical resize/move arrow shape
  RESIZE_NWSE = 7, // Top-left to bottom-right diagonal resize/move arrow shape
  RESIZE_NESW =
      8, // The top-right to bottom-left diagonal resize/move arrow shape
  RESIZE_ALL = 9,  // The omnidirectional resize/move cursor shape
  NOT_ALLOWED = 10 // The operation-not-allowed shape
};

// Gamepad buttons
enum class GamepadButton {
  UNKNOWN = 0,      // Unknown button, just for error checking
  LEFT_FACE_UP,     // Gamepad left DPAD up button
  LEFT_FACE_RIGHT,  // Gamepad left DPAD right button
  LEFT_FACE_DOWN,   // Gamepad left DPAD down button
  LEFT_FACE_LEFT,   // Gamepad left DPAD left button
  RIGHT_FACE_UP,    // Gamepad right button up (i.e. PS3: Triangle,
                    // Xbox: Y)
  RIGHT_FACE_RIGHT, // Gamepad right button right (i.e. PS3:
                    // Circle, Xbox: B)
  RIGHT_FACE_DOWN,  // Gamepad right button down (i.e. PS3: Cross,
                    // Xbox: A)
  RIGHT_FACE_LEFT,  // Gamepad right button left (i.e. PS3:
                    // Square, Xbox: X)
  LEFT_TRIGGER_1,   // Gamepad top/back trigger left (first), it
                    // could be a trailing button
  LEFT_TRIGGER_2,   // Gamepad top/back trigger left (second), it
                    // could be a trailing button
  RIGHT_TRIGGER_1,  // Gamepad top/back trigger right (first), it
                    // could be a trailing button
  RIGHT_TRIGGER_2,  // Gamepad top/back trigger right (second), it
                    // could be a trailing button
  MIDDLE_LEFT,      // Gamepad center buttons, left one (i.e. PS3:
                    // Select)
  MIDDLE,           // Gamepad center buttons, middle one (i.e. PS3: PS,
                    // Xbox: XBOX)
  MIDDLE_RIGHT,     // Gamepad center buttons, right one (i.e. PS3:
                    // Start)
  LEFT_THUMB,       // Gamepad joystick pressed button left
  RIGHT_THUMB       // Gamepad joystick pressed button right
};

// Gamepad axis
enum class GamepadAxis {
  LEFT_X = 0,       // Gamepad left stick X axis
  LEFT_Y = 1,       // Gamepad left stick Y axis
  RIGHT_X = 2,      // Gamepad right stick X axis
  RIGHT_Y = 3,      // Gamepad right stick Y axis
  LEFT_TRIGGER = 4, // Gamepad back trigger left, pressure level: [1..-1]
  RIGHT_TRIGGER = 5 // Gamepad back trigger right, pressure level: [1..-1]
};

// Material map index
enum class MaterialMapIndex {
  DIFFUSE = 0, // Albedo material
  SPECULAR,    // Metalness material
  NORMAL,      // Normal material
  ROUGHNESS,   // Roughness material
  OCCLUSION,   // Ambient occlusion material
  EMISSION,    // Emission material
  HEIGHT,      // Heightmap material
  CUBEMAP,     // Cubemap material (NOTE: Uses GL_TEXTURE_CUBE_MAP)
  IRRADIANCE,  // Irradiance material (NOTE: Uses
               // GL_TEXTURE_CUBE_MAP)
  PREFILTER,   // Prefilter material (NOTE: Uses GL_TEXTURE_CUBE_MAP)
  BRDF         // Brdf material
};

// Shader location index
enum class ShaderLocationIndex {
  VERTEX_POSITION = 0, // Shader location: vertex attribute: position
  VERTEX_TEXCOORD01,   // Shader location: vertex attribute: texcoord01
  VERTEX_TEXCOORD02,   // Shader location: vertex attribute: texcoord02
  VERTEX_NORMAL,       // Shader location: vertex attribute: normal
  VERTEX_TANGENT,      // Shader location: vertex attribute: tangent
  VERTEX_Color,        // Shader location: vertex attribute: Color
  MATRIX_MVP,          // Shader location: matrix uniform:
                       // model-view-projection
  MATRIX_VIEW,         // Shader location: matrix uniform: view (camera
                       // transform)
  MATRIX_PROJECTION,   // Shader location: matrix uniform: projection
  MATRIX_MODEL,        // Shader location: matrix uniform: model (transform)
  MATRIX_NORMAL,       // Shader location: matrix uniform: normal
  VECTOR_VIEW,         // Shader location: vector uniform: view
  Color_DIFFUSE,       // Shader location: vector uniform: diffuse Color
  Color_SPECULAR,      // Shader location: vector uniform: specular Color
  Color_AMBIENT,       // Shader location: vector uniform: ambient Color
  MAP_ALBEDO,          // Shader location: sampler2d texture: albedo (same as:
                       // MAP_DIFFUSE)
  MAP_METALNESS,       // Shader location: sampler2d texture: metalness
                       // (same as: MAP_SPECULAR)
  MAP_NORMAL,          // Shader location: sampler2d texture: normal
  MAP_ROUGHNESS,       // Shader location: sampler2d texture: roughness
  MAP_OCCLUSION,       // Shader location: sampler2d texture: occlusion
  MAP_EMISSION,        // Shader location: sampler2d texture: emission
  MAP_HEIGHT,          // Shader location: sampler2d texture: height
  MAP_CUBEMAP,         // Shader location: samplerCube texture: cubemap
  MAP_IRRADIANCE,      // Shader location: samplerCube texture: irradiance
  MAP_PREFILTER,       // Shader location: samplerCube texture: prefilter
  MAP_BRDF,            // Shader location: sampler2d texture: brdf
  VERTEX_BONEIDS,      // Shader location: vertex attribute: boneIds
  VERTEX_BONEWEIGHTS,  // Shader location: vertex attribute:
                       // boneWeights
  BONE_MATRICES,       // Shader location: array of matrices uniform:
                       // boneMatrices
  VERTEX_INSTANCE_TX   // Shader location: vertex attribute:
                       // instanceTransform
};

// Shader uniform data type
enum class ShaderUniformDataType {
  FLOAT = 0, // Shader uniform type: float
  Vec2,      // Shader uniform type: Vec2 (2 float)
  Vec3,      // Shader uniform type: Vec3 (3 float)
  Vec4,      // Shader uniform type: Vec4 (4 float)
  INT,       // Shader uniform type: int
  IVec2,     // Shader uniform type: iVec2 (2 int)
  IVec3,     // Shader uniform type: iVec3 (3 int)
  IVec4,     // Shader uniform type: iVec4 (4 int)
  UINT,      // Shader uniform type: unsigned int
  UIVec2,    // Shader uniform type: uiVec2 (2 unsigned int)
  UIVec3,    // Shader uniform type: uiVec3 (3 unsigned int)
  UIVec4,    // Shader uniform type: uiVec4 (4 unsigned int)
  SAMPLER2D  // Shader uniform type: sampler2d
};

// Shader attribute data types
enum class ShaderAttributeDataType {
  FLOAT = 0, // Shader attribute type: float
  Vec2,      // Shader attribute type: Vec2 (2 float)
  Vec3,      // Shader attribute type: Vec3 (3 float)
  Vec4       // Shader attribute type: Vec4 (4 float)
};

// Color blending modes (pre-defined)
enum class BlendMode {
  ALPHA = 0,         // Blend textures considering alpha (default)
  ADDITIVE,          // Blend textures adding Colors
  MULTIPLIED,        // Blend textures multiplying Colors
  ADD_ColorS,        // Blend textures adding Colors (alternative)
  SUBTRACT_ColorS,   // Blend textures subtracting Colors (alternative)
  ALPHA_PREMULTIPLY, // Blend premultiplied textures considering alpha
  CUSTOM,            // Blend textures using custom src/dst factors (use
                     // rlSetBlendFactors())
  CUSTOM_SEPARATE    // Blend textures using custom rgb/alpha separate
                     // src/dst factors (use rlSetBlendFactorsSeparate())
};

/**

  We will do 3D stuff in the future. Not now, but definitely later...

*/

// // Camera system modes
// enum class CameraMode {
//   CUSTOM = 0, // Camera custom, controlled by user (UpdateCamera() does
//   nothing) FREE,       // Camera free mode ORBITAL,    // Camera orbital,
//   around target, zoom supported FIRST_PERSON, // Camera first person
//   THIRD_PERSON  // Camera third person
// };

// // Camera projection
// enum class CameraProjection {
//   PERSPECTIVE = 0, // Perspective projection
//   ORTHOGRAPHIC     // Orthographic projection
// };

// // Camera, defines position/orientation in 3d space
// class Camera {
//   Vec3 position; // Camera position
//   Vec3 target;   // Camera target it looks-at
//   Vec3 up;       // Camera up vector (rotation over its axis)
//   float fovy;    // Camera field-of-view aperture in Y (degrees) in
//   perspective,
//                  // used as near plane width in orthographic
//   int projection; // Camera projection: PERSPECTIVE or
//   // ORTHOGRAPHIC

// public:
//   Camera(Vec3 position, Vec3 target, Vec3 up, float fovy,
//          CameraProjection projection);
//   void update(CameraMode mode);
//   void update_pro(Vec3 movement, Vec3 rotation, float zoom);
// };

// // BoundingBox
// class BoundingBox {
//   Vec3 min; // Minimum vertex box-corner
//   Vec3 max; // Maximum vertex box-corner
// };

// Mesh, vertex data and vao/vbo
// class Mesh {
//   int vertexCount;   // Number of vertices stored in arrays
//   int triangleCount; // Number of triangles stored (indexed or not)

//   // Vertex attributes data
//   float *vertices;  // Vertex position (XYZ - 3 components per vertex)
//                     // (shader-location = 0)
//   float *texcoords; // Vertex texture coordinates (UV - 2 components per
//   vertex)
//                     // (shader-location = 1)
//   float *texcoords2; // Vertex texture second coordinates (UV - 2 components
//   per
//                      // vertex) (shader-location = 5)
//   float *normals;    // Vertex normals (XYZ - 3 components per vertex)
//                      // (shader-location = 2)
//   float *tangents;   // Vertex tangents (XYZW - 4 components per vertex)
//                      // (shader-location = 4)
//   unsigned char *Colors;   // Vertex Colors (RGBA - 4 components per vertex)
//                            // (shader-location = 3)
//   unsigned short *indices; // Vertex indices (in case vertex data comes
//   indexed)

//   // Animation vertex data
//   float
//       *animVertices;  // Animated vertex positions (after bones
//       transformations)
//   float *animNormals; // Animated normals (after bones transformations)
//   unsigned char
//       *boneIds; // Vertex bone ids, max 255 bone ids, up to 4 bones influence
//       by
//                 // vertex (skinning) (shader-location = 6)
//   float *boneWeights;   // Vertex bone weight, up to 4 bones influence by
//   vertex
//                         // (skinning) (shader-location = 7)
//   Matrix *boneMatrices; // Bones animated transformation matrices
//   int boneCount;        // Number of bones

//   // OpenGL identifiers
//   unsigned int vaoId;  // OpenGL Vertex Array Object id
//   unsigned int *vboId; // OpenGL Vertex Buffer Objects id (default vertex
//   data)

// public:
//   BoundingBox calc_bounding_box(Mesh mesh);
//   void gen_tangents(Mesh *mesh);
//   static Mesh gen_poly(int sides, float radius);
//   static Mesh gen_plane(float width, float length, int resX, int resZ);
//   static Mesh gen_cube(float width, float height, float length);
//   static Mesh gen_sphere(float radius, int rings, int slices);
//   static Mesh gen_hemisphere(float radius, int rings, int slices);
//   static Mesh gen_cylinder(float radius, float height, int slices);
//   static Mesh gen_cone(float radius, float height, int slices);
//   static Mesh gen_torus(float radius, float size, int radSeg, int sides);
//   static Mesh gen_knot(float radius, float size, int radSeg, int sides);
//   static Mesh gen_heightmap(Image heightmap, Vec3 size);
//   static Mesh gen_cubicmap(Image cubicmap, Vec3 cubeSize);
// };

// // MaterialMap
// class MaterialMap {
// public:
//   Texture texture; // Material map texture
//   Color Color;     // Material map Color
//   float value;     // Material map value
// };

// // Material, includes shader and maps
// class Material {
//   Shader shader;     // Material shader
//   MaterialMap *maps; // Material maps array (MAX_MATERIAL_MAPS)
//   float params[4];   // Material generic parameters (if required)
// public:
//   void set_texture(Material *material, int mapType, Texture texture);
// };

// // Transform, vertex transformation data
// class Transform {
// public:
//   Vec3 translation; // Translation
//   Quaternion rotation; // Rotation
//   Vec3 scale;       // Scale
// };

// // Bone, skeletal animation bone
// class BoneInfo {
// public:
//   char name[32]; // Bone name
//   int parent;    // Bone parent
// };

// // ModelAnimation
// class ModelAnimation {
//   int boneCount;          // Number of bones
//   int frameCount;         // Number of animation frames
//   BoneInfo *bones;        // Bones information (skeleton)
//   Transform **framePoses; // Poses array by frame
//   char name[32];          // Animation name
// };

// // Model, meshes, materials and animation data
// class Model {
//   Matrix transform; // Local transform matrix

//   int meshCount;       // Number of meshes
//   int materialCount;   // Number of materials
//   Mesh *meshes;        // Meshes array
//   Material *materials; // Materials array
//   int *meshMaterial;   // Mesh material number

//   // Animation data
//   int boneCount;       // Number of bones
//   BoneInfo *bones;     // Bones information (skeleton)
//   Transform *bindPose; // Bones base transformation (pose)

// public:
//   BoundingBox calc_bounding_box();
//   void set_mesh_material(int meshId, int materialId);

//   void update_model_animation(Model model, ModelAnimation anim, int frame);
//   void update_model_animation_bones(Model model, ModelAnimation anim,
//                                     int frame);
// };
