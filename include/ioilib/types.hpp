#pragma once

// Vector2, 2 components
#include <cstdint>
#include <optional>
#include <string.h>
#include <string>
#include <vector>

#ifdef VEC_AS_C_STRUCT
extern "C" typedef struct Vec2_t {
  float x; // Vector x component
  float y; // Vector y component
} Vec2;
#else
class Vec2 {
public:
  float x; // Vector x component
  float y; // Vector y component
  Vec2(float x, float y) : x(x), y(y) {};

#if __cplusplus >= 202002L
  auto operator<=>(const Vec2 &) const = default;
#endif
};
#endif

#ifdef VEC_AS_C_STRUCT
extern "C" typedef struct Vec3_t {
  float x; // Vector x component
  float y; // Vector y component
  float z; // Vector z component
} Vec3;
#else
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
#endif

#ifdef VEC_AS_C_STRUCT
extern "C" typedef struct Vec4_t {
  float x; // Vector x component
  float y; // Vector y component
  float z; // Vector z component
  float w; // Vector w component
} Vec4;
#else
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
#endif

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

// The format of an image being loaded.
enum class ImageFormat : uint8_t {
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
enum class TextureFilter : uint8_t {
  Point,  // No filter, just pixel approximation
  Linear, // Linear filtering
};

// Texture parameters: wrap mode
enum class TextureWrap : uint8_t {
  Repeat = 0,   // Repeats texture in tiled mode
  Clamp,        // Clamps texture to edge pixel in tiled mode
  MirrorRepeat, // Mirrors and repeats the texture in tiled mode
  MirrorClamp   // Mirrors and clamps to border the texture in tiled
                // mode
};

// Texture, tex data stored in GPU memory (VRAM)
class Texture {
public:
  virtual int width() = 0;
  virtual int height() = 0;
  // virtual PixelFormat format() = 0;

  virtual void set_filter(TextureFilter filter) = 0;
  virtual void set_wrap(TextureWrap wrap) = 0;

  /// Set the shader this texture will be drawn with.
  virtual void set_shader(class Shader *shader) = 0;

  /// Get the texture's bounding box
  inline Rectangle bounding_box() { return Rectangle(0, 0, width(), height()); }
};

// Shader
class Shader {
public:
  // Transparent class representing the location that a shader attribute is at.
  class Location {
    int mLoc;
  };

  // Get the Shader location corresponding to a certain name.
  Location get_location(std::string attribName);

  void set_value(Location loc, Vec2 vec);
};

/**
    Font Metrics
*/
class FontMetrics {
public: /**
     The global ascenders for the font.
 */
  Vec2 ascender;

  /**
      The global descenders for the font.
  */
  Vec2 descender;

  /**
      The global line gaps for the font.
  */
  Vec2 lineGap;

  /**
      The global max extents for glyphs.
  */
  Vec2 maxExtent;

  /**
      The global max advances for glyphs.
  */
  Vec2 maxAdvance;

  /**
      Minimum start bearing.
  */
  Vec2 minBearingStart;

  /**
      Minimum end bearing.
  */
  Vec2 minBearingEnd;
};

/**
    Glyph Metrics
*/
class GlyphMetrics {
public:
  /**
      The bounding box of the glyph.
  */
  struct rect_t {
    float xMin;
    float xMax;
    float yMin;
    float yMax;
  } bounds;

  /**
      The bearing for the glyph.
  */
  Vec2 bearing;

  /**
      The advance for the glyph.
  */
  Vec2 advance;

  /**
      The overall scale applied to the glyph.
  */
  float scale;

  /**
      Synthetic thickness to apply. (default: 1)
  */
  float thickness;

  /**
      Synthetic shear to apply. (default: 1)
  */
  float shear;
};

enum class GlyphType {
  None = 0x00,
  SBIX = 0x01,
  EBDT = 0x02,
  CBDT = 0x04,
  Bitmap = SBIX | EBDT | CBDT,
  TTF = 0x10,
  CFF = 0x20,
  CFF2 = 0x40,
  Outline = TTF | CFF | CFF2,
  SVG = 0x100,
  ANY = Bitmap | Outline | SVG
};

class FontCollection {
  struct ha_collection_t *mCollection;

public:
  ~FontCollection();
  static FontCollection create_from_system(bool update);
  static FontCollection create();
  uint32_t family_count();
  std::vector<class FontFamily *> families();
  void add_family(class FontFamily fam);
};

class FontFamily {
  struct ha_family_t *mFamily;
  friend std::vector<FontFamily *> FontCollection::families();
  friend void FontCollection::add_family(FontFamily fam);

public:
  ~FontFamily();
  std::string name();
  uint32_t face_info_count();
  std::vector<class FontInfo *> face_infos();
  bool has_character(uint32_t character);
  class FontInfo first_with(uint32_t character);
  void add_face_info(FontInfo info);
};

class FontInfo {
  struct ha_info_t *mInfo;
  friend std::vector<FontInfo *> FontFamily::face_infos();
  friend FontInfo FontFamily::first_with(uint32_t character);
  friend void FontFamily::add_face_info(FontInfo info);

public:
  ~FontInfo();
  std::string path();
  std::string name();
  std::string postscript_name();
  std::string family_name();
  std::string subfamily_name();
  std::string sample_text();
  GlyphType outline_type();
  bool is_variable();
  bool is_realizable();
  bool has_character(char character);
  class Font realize();
};

class FontFile {
  struct ha_fontfile_t *mFontFile;

public:
  ~FontFile();
  /**
    Creates a new font for the given memory slice
  */
  static FontFile from_memory(std::vector<uint8_t> data);
  /**
    Creates a new font for the given memory slice with a given name.
  */
  static FontFile from_memory_with_name(std::vector<uint8_t> data,
                                        std::string name);
  /**
    Creates a new font for the given file path
  */
  static FontFile from_file(std::string name);

  /**
    Gets the type name of the font file, in UTF-8 encoding.
  */
  std::string type();
  /**
    Gets the name of the font file, in UTF-8 encoding.
  */
  std::string name();
  /**
    Gets the list of fonts within the file.
  */
  std::vector<class Font *> fonts();
};

class Font {
  struct ha_font_t *mFont;

  friend std::vector<class Font *> FontFile::fonts();
  friend Font FontInfo::realize();

public:
  ~Font();

  /**
    Gets the postscript name of the font.
  */
  std::string name();
  /**
    Gets the family name of the font.
  */
  std::string family();
  /**
    Gets the subfamily name of the font.
  */
  std::string subfamily();
  /**
    Gets the type name of the font.
  */
  std::string type();
  /**
    Gets amount of glyphs stored within the font.
  */
  uint32_t glyph_count();
  /**
    Gets Units per EM of the font.
  */
  uint32_t upem();
  /**
    Gets lowest recommended pixels-per-EM of the font.
  */
  uint32_t lowest_ppem();
  /**
    Gets the global metrics of the font.
  */
  FontMetrics global_metrics();
  /**
    Gets the base ID of a glyph within the font associated
    with the given code point.
  */
  uint32_t find_glyph(uint32_t codepoint);
  /**
    Gets the metrics for the given glyph ID.
  */
  GlyphMetrics glyph_metrics_for(uint32_t glyphID);
  /**
    Creates a new face object from the font.
  */
  class FontFace create_face();
};

/**
  Bitmap returned by Glyph::rasterize and Glyph::rasterize_aliased
*/
class Bitmap {
public:
  std::vector<uint8_t> data;
  uint32_t width;
  uint32_t height;
};

class FontFace {
  struct ha_face_t *mFace;

  friend FontFace Font::create_face();

public:
  ~FontFace();

  /**
    Gets Units per EM of the font face.
  */
  uint32_t upem();
  /**
    Gets scale of the font face.
  */
  uint32_t scale();
  /**
    Gets pixels-per-EM of the font face.
  */
  uint32_t ppem();
  /**
    Gets amount of glyphs stored within the font face.
  */
  uint32_t glyph_count();
  /**
    Gets the face which is used when the given face does not
    contain a glyph.
  */
  FontFace fallback();
  /**
    Sets the face which is used when the given face does not
    contain a glyph. The face can belong to a different font.
  */
  void set_fallback(FontFace face);
  /**
    Gets whether hinting is requested for the face.
  */
  bool hinting();
  /**
    Sets whether hinting is requested for the face.
  */
  void set_hinting(bool value);
  /**
    Gets the dots-per-inch of the font face, defaults to 96.
  */
  float dpi();
  /**
    Sets the dots-per-inch of the font face.
  */
  void set_dpi(float value);
  /**
    Gets the point size of the font face.
  */
  float pt();
  /**
    Sets the point size of the font face.
  */
  void set_pt(float value);
  /**
    Gets the pixel size of the font face.
  */
  float px();
  /**
    Sets the pixel size of the font face.
  */
  void set_px(float value);
  /**
    Gets the scaled global metrics of the font face.
  */
  FontMetrics global_metrics();
  class Glyph glyph(uint32_t glyphId, GlyphType type);
};

class Glyph {
  struct ha_glyph_t *mGlyph;
  friend Glyph FontFace::glyph(uint32_t glyphId, GlyphType type);

public:
  ~Glyph();

  /**
    Gets the metrics for the glyph.
  */
  GlyphMetrics metrics();

  /**
    Gets the ID of the glyph.
  */
  uint32_t id();

  /**
    Gets the type of data associated with the glyph.
  */
  GlyphType type();

  /**
    Gets whether the glyph has any data associated with it.
  */
  bool has_data();

  /**
    Gets the SVG data associated with the glyph (if any)
  */
  std::optional<std::wstring> svg();

  /**
    Tries to rasterize the given glyph to the given buffer.
  */
  Bitmap rasterize();

  /**
    Tries to rasterize the given glyph to the given buffer; rasterization
  happens without anti-aliasing.
  */
  Bitmap rasterize_aliased();
};

// Keyboard keys (US keyboard layout)
// NOTE: Use GetKeyPressed() to allow redefining
// required keys for alternative layouts
enum class KeyboardKey : uint8_t {
  Null = 0,      // Key: NULL, used for no key pressed
  APOSTROPHE,    // Key: '
  COMMA,         // Key: ,
  MINUS,         // Key: -
  PERIOD,        // Key: .
  SLASH,         // Key: /
  ZERO,          // Key: 0
  ONE,           // Key: 1
  TWO,           // Key: 2
  THREE,         // Key: 3
  FOUR,          // Key: 4
  FIVE,          // Key: 5
  SIX,           // Key: 6
  SEVEN,         // Key: 7
  EIGHT,         // Key: 8
  NINE,          // Key: 9
  SEMICOLON,     // Key: ;
  EQUAL,         // Key: =
  A,             // Key: A | a
  B,             // Key: B | b
  C,             // Key: C | c
  D,             // Key: D | d
  E,             // Key: E | e
  F,             // Key: F | f
  G,             // Key: G | g
  H,             // Key: H | h
  I,             // Key: I | i
  J,             // Key: J | j
  K,             // Key: K | k
  L,             // Key: L | l
  M,             // Key: M | m
  N,             // Key: N | n
  O,             // Key: O | o
  P,             // Key: P | p
  Q,             // Key: Q | q
  R,             // Key: R | r
  S,             // Key: S | s
  T,             // Key: T | t
  U,             // Key: U | u
  V,             // Key: V | v
  W,             // Key: W | w
  X,             // Key: X | x
  Y,             // Key: Y | y
  Z,             // Key: Z | z
  LEFT_BRACKET,  // Key: [
  BACKSLASH,     // Key: '\'
  RIGHT_BRACKET, // Key: ]
  GRAVE,         // Key: `
  SPACE,         // Key: Space
  ESCAPE,        // Key: Esc
  ENTER,         // Key: Enter
  TAB,           // Key: Tab
  BACKSPACE,     // Key: Backspace
  INSERT,        // Key: Ins
  DELETE,        // Key: Del
  RIGHT,         // Key: Cursor right
  LEFT,          // Key: Cursor left
  DOWN,          // Key: Cursor down
  UP,            // Key: Cursor up
  PAGE_UP,       // Key: Page up
  PAGE_DOWN,     // Key: Page down
  HOME,          // Key: Home
  END,           // Key: End
  CAPS_LOCK,     // Key: Caps lock
  SCROLL_LOCK,   // Key: Scroll down
  NUM_LOCK,      // Key: Num lock
  PRINT_SCREEN,  // Key: Print screen
  PAUSE,         // Key: Pause
  F1,            // Key: F1
  F2,            // Key: F2
  F3,            // Key: F3
  F4,            // Key: F4
  F5,            // Key: F5
  F6,            // Key: F6
  F7,            // Key: F7
  F8,            // Key: F8
  F9,            // Key: F9
  F10,           // Key: F10
  F11,           // Key: F11
  F12,           // Key: F12
  LEFT_SHIFT,    // Key: Shift left
  LEFT_CONTROL,  // Key: Control left
  LEFT_ALT,      // Key: Alt left
  LEFT_SUPER,    // Key: Super left
  RIGHT_SHIFT,   // Key: Shift right
  RIGHT_CONTROL, // Key: Control right
  RIGHT_ALT,     // Key: Alt right
  RIGHT_SUPER,   // Key: Super right
  KB_MENU,       // Key: KB menu
  KP_0,          // Key: Keypad 0
  KP_1,          // Key: Keypad 1
  KP_2,          // Key: Keypad 2
  KP_3,          // Key: Keypad 3
  KP_4,          // Key: Keypad 4
  KP_5,          // Key: Keypad 5
  KP_6,          // Key: Keypad 6
  KP_7,          // Key: Keypad 7
  KP_8,          // Key: Keypad 8
  KP_9,          // Key: Keypad 9
  KP_DECIMAL,    // Key: Keypad .
  KP_DIVIDE,     // Key: Keypad /
  KP_MULTIPLY,   // Key: Keypad *
  KP_SUBTRACT,   // Key: Keypad -
  KP_ADD,        // Key: Keypad +
  KP_ENTER,      // Key: Keypad Enter
  KP_EQUAL,      // Key: Keypad =
};

// Mouse buttons
enum class MouseButton : uint8_t {
  LEFT = 0,    // Mouse button left
  RIGHT = 1,   // Mouse button right
  MIDDLE = 2,  // Mouse button middle (pressed wheel)
  SIDE = 3,    // Mouse button side (advanced mouse device)
  EXTRA = 4,   // Mouse button extra (advanced mouse device)
  FORWARD = 5, // Mouse button forward (advanced mouse device)
  BACK = 6,    // Mouse button back (advanced mouse device)
};

// Mouse cursor
enum class MouseCursor : uint8_t {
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

// Color blending modes (pre-defined)
enum class BlendMode : uint8_t {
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

// gamepad button
enum class GamepadButton : uint8_t {};

// gamepad axis
enum class GamepadAxis : uint8_t {};

// Union class representing all the engine's types, + basic C types.
// This is used in place of function overloading within the engine, both for
// better FFI compatibility, and because function overloading makes me want to
// shrivel up.
class Variable {
  enum class Type : uint8_t {
    I8,
    U8,
    I16,
    U16,
    I32,
    U32,
    F32,
    F64,
    F80,
    Char,
    CharArray,
    ConstCharArray,
    Vec2,
    Vec3,
    Vec4,
    Color,
    Rectangle,
    ImageFormat,
    TextureFilter,
    TextureWrap,
    Texture,
    Shader,
    KeyboardKey,
    MouseButton,
    MouseCursor,
    BlendMode,
    GamepadButton,
    GamepadAxis,
    FontMetrics,
    GlyphMetrics,
  } mType;
  union value {
    int8_t i8;
    uint8_t u8;
    int16_t i16;
    uint16_t u16;
    int32_t i32;
    uint32_t u32;
    float f32;
    double f64;
    long double f80;
    char _char;
    char *char_array;
    const char *const_char_array;
    Vec2 vec2;
    Vec3 vec3;
    Vec4 vec4;
    Color color;
    Rectangle rectangle;
    ImageFormat image_format;
    TextureFilter texture_filter;
    TextureWrap texture_wrap;
    Texture *texture;
    Shader *shader;
    KeyboardKey keyboard_key;
    MouseButton mouse_button;
    MouseCursor mouse_cursor;
    BlendMode blend_mode;
    GamepadButton gamepad_button;
    GamepadAxis gamepad_axis;
    FontMetrics font_metrics;
    GlyphMetrics glyph_metrics;

    // this is so the stuff above doesn't break. this should always go unused
    // lmao.
    value() { memset(this, 0, sizeof(value)); }
  } mUnion;

public:
  Variable operator=(int8_t);
  Variable operator=(uint8_t);
  Variable operator=(int16_t);
  Variable operator=(uint16_t);
  Variable operator=(int32_t);
  Variable operator=(uint32_t);
  Variable operator=(float);
  Variable operator=(double);
  Variable operator=(long double);
  Variable operator=(char);
  Variable operator=(char *);
  Variable operator=(const char *);
  Variable operator=(Vec2);
  Variable operator=(Vec3);
  Variable operator=(Vec4);
  Variable operator=(Color);
  Variable operator=(Rectangle);
  Variable operator=(ImageFormat);
  Variable operator=(TextureFilter);
  Variable operator=(TextureWrap);
  Variable operator=(Texture *);
  Variable operator=(Shader *);
  Variable operator=(KeyboardKey);
  Variable operator=(MouseButton);
  Variable operator=(MouseCursor);
  Variable operator=(BlendMode);
  Variable operator=(GamepadButton);
  Variable operator=(GamepadAxis);
  Variable operator=(GlyphMetrics);
  Variable operator=(FontMetrics);

  Variable(int8_t);
  Variable(uint8_t);
  Variable(int16_t);
  Variable(uint16_t);
  Variable(int32_t);
  Variable(uint32_t);
  Variable(float);
  Variable(double);
  Variable(long double);
  Variable(char);
  Variable(char *);
  Variable(const char *);
  Variable(Vec2);
  Variable(Vec3);
  Variable(Vec4);
  Variable(Color);
  Variable(Rectangle);
  Variable(ImageFormat);
  Variable(TextureFilter);
  Variable(TextureWrap);
  Variable(Texture *);
  Variable(Shader *);
  Variable(KeyboardKey);
  Variable(MouseButton);
  Variable(MouseCursor);
  Variable(BlendMode);
  Variable(GamepadButton);
  Variable(GamepadAxis);
  Variable(GlyphMetrics);
  Variable(FontMetrics);
};