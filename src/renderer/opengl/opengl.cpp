#include "opengl.hpp"
#include "glad.h"
#include "ioilib/types.hpp"
#include "ioilib/utils/panic.hpp"
#include "ioilib/utils/print.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

auto stride = (9 * sizeof(float));

GLRenderer::GLRenderer(WindowWithVulkanAndGL *win, bool *avail) : mWindow(win) {
  if (!win->gl_setup()) {
    *avail = false;
    return;
  } else {
    *avail = true;
  }

  if (gladLoadGL() == 0) {
    printf("Failed to initialize OpenGL context\n");
    *avail = false;
    return;
  }
  printf("Loaded OpenGL %d.%d\n", GLVersion.major, GLVersion.minor);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
};
GLRenderer::~GLRenderer() {};

void GLRenderer::begin_rendering() { mWindow->gl_make_current(); };
void GLRenderer::end_rendering() { mWindow->gl_swap_buffers(); };

void GLRenderer::begin_texture_render(Texture *target) {};
void GLRenderer::end_texture_render() {};

void GLRenderer::set_shader(Shader *shader) {
  this->mShader = reinterpret_cast<GLShader *>(shader);
};
void GLRenderer::reset_shader() { this->set_shader(default_shader()); };

void GLRenderer::clear_background(Color color) {
  glClearColor(color.r / 255., color.g / 255., color.b / 255., color.a / 255.);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
};
int64_t GLRenderer::fps() { return 0; };
void GLRenderer::set_target_fps(int64_t fps) {};
Texture *GLRenderer::load_texture_from_image(Image image) {
  uint32_t imWidth = image.width();
  uint32_t imHeight = image.height();

  std::vector<uint8_t> imageData = image.as_slice();

  GLTexture *tex = reinterpret_cast<GLTexture *>(load_texture_blank_ex(
      imWidth, imHeight, imWidth * imHeight * 4 * sizeof(uint8_t),
      TextureFormat::R8G8B8A8_SRGB));

  update_texture(tex, imageData);

  glBindVertexArray(tex->mVAO);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
                        (void *)offsetof(Vertex, color));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                        (void *)offsetof(Vertex, tex_coord));
  glEnableVertexAttribArray(2);

  return tex;
};
Texture *GLRenderer::load_texture_blank(uint32_t width, uint32_t height) {
  int imageSize = width * height * 4 * sizeof(uint8_t);

  return load_texture_blank_ex(width, height, imageSize,
                               TextureFormat::R8G8B8A8_SRGB);
};
Texture *GLRenderer::load_texture_blank_ex(uint32_t width, uint32_t height,
                                           uint32_t length,
                                           TextureFormat format) {
  GLuint id;
  unsigned char *data = (unsigned char *)malloc(length);
  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);

  auto t = new GLTexture(id, width, height, data, length);

  glGenVertexArrays(1, &t->mVAO);
  glGenBuffers((sizeof(t->mBuffers.buffers) / sizeof(unsigned int)),
               t->mBuffers.buffers);

  t->set_shader(default_shader());

  return t;
};
void GLRenderer::update_texture(Texture *texture, std::vector<uint8_t> data) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(texture);
  memcpy(gtexture->mData, data.data(), gtexture->mLength);

  glBindTexture(GL_TEXTURE_2D, gtexture->mID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, gtexture->mWidth, gtexture->mHeight,
               0, GL_RGBA, GL_UNSIGNED_BYTE, gtexture->mData);
};

void GLRenderer::draw_texture_opt(TextureOptions opts) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(opts.texture);
  auto source = opts.source;
  auto dest = opts.dest;
  auto tint = opts.tint;
  auto origin = opts.origin;

  auto srcWidth = (float)opts.texture->width();
  auto srcHeight = (float)opts.texture->height();
  auto dstWidth = (float)mWindow->width() / 2.0;
  auto dstHeight = (float)mWindow->height() / 2.0;

  auto sx = (source.x / srcWidth);
  auto sy = (source.y / srcHeight);
  auto sw = (source.width / srcWidth);
  auto sh = (source.height / srcHeight);

  auto dx = (dest.x / dstWidth) - 1.0f;
  auto dy = (dest.y / dstHeight) - 1.0f;

  auto dw = (dest.width / dstWidth);
  auto dh = (dest.height / dstHeight);

  auto ox = (origin.x / dstWidth);
  auto oy = (origin.y / dstHeight);

  gtexture->mVerts[0].tex_coord.x = sx;
  gtexture->mVerts[0].tex_coord.y = sy;
  gtexture->mVerts[1].tex_coord.x = sx + sw;
  gtexture->mVerts[1].tex_coord.y = sy;
  gtexture->mVerts[2].tex_coord.x = sx + sw;
  gtexture->mVerts[2].tex_coord.y = sy + sh;
  gtexture->mVerts[3].tex_coord.x = sx;
  gtexture->mVerts[3].tex_coord.y = sy + sh;

  if (opts.rotation == 0) [[likely]] {
    gtexture->mPos[0].x = (float)(dx - ox);
    gtexture->mPos[0].y = (float)(dy - oy);
    gtexture->mPos[1].x = (float)((dx + dw) - ox);
    gtexture->mPos[1].y = (float)(dy - oy);
    gtexture->mPos[3].x = (float)(dx - ox);
    gtexture->mPos[3].y = (float)((dy + dh) - oy);
    gtexture->mPos[2].x = (float)((dx + dw) - ox);
    gtexture->mPos[2].y = (float)((dy + dh) - oy);
  } else {
    float sinRotation = sinf(opts.rotation);
    float cosRotation = cosf(opts.rotation);

    gtexture->mPos[0].x = dx + -ox * cosRotation - -oy * sinRotation;
    gtexture->mPos[0].y = dy + -ox * sinRotation + -oy * cosRotation;

    gtexture->mPos[1].x = dx + (-ox + dw) * cosRotation - -oy * sinRotation;
    gtexture->mPos[1].y = dy + (-ox + dw) * sinRotation + -oy * cosRotation;

    gtexture->mPos[2].x =
        dx + (-ox + dw) * cosRotation - (-oy + dh) * sinRotation;
    gtexture->mPos[2].y =
        dy + (-ox + dw) * sinRotation + (-oy + dh) * cosRotation;

    gtexture->mPos[3].x = dx + -ox * cosRotation - (-oy + dh) * sinRotation;
    gtexture->mPos[3].y = dy + -ox * sinRotation + (-oy + dh) * cosRotation;
  }

  if (opts.flippedX && !opts.flippedY) {
    gtexture->mVerts[0].pos = gtexture->mPos[1];
    gtexture->mVerts[1].pos = gtexture->mPos[0];
    gtexture->mVerts[2].pos = gtexture->mPos[3];
    gtexture->mVerts[3].pos = gtexture->mPos[2];
  } else if (!opts.flippedX && opts.flippedY) {
    gtexture->mVerts[0].pos = gtexture->mPos[3];
    gtexture->mVerts[1].pos = gtexture->mPos[2];
    gtexture->mVerts[2].pos = gtexture->mPos[1];
    gtexture->mVerts[3].pos = gtexture->mPos[0];
  } else if (opts.flippedX && opts.flippedY) {
    gtexture->mVerts[0].pos = gtexture->mPos[2];
    gtexture->mVerts[1].pos = gtexture->mPos[3];
    gtexture->mVerts[2].pos = gtexture->mPos[0];
    gtexture->mVerts[3].pos = gtexture->mPos[1];
  } else [[likely]] {
    gtexture->mVerts[0].pos = gtexture->mPos[0];
    gtexture->mVerts[1].pos = gtexture->mPos[1];
    gtexture->mVerts[2].pos = gtexture->mPos[2];
    gtexture->mVerts[3].pos = gtexture->mPos[3];
  }

  // color
  for (int i = 0; i < 4; i++) {
    gtexture->mVerts[i].color.r = (tint.r / 255.0);
    gtexture->mVerts[i].color.g = (tint.g / 255.0);
    gtexture->mVerts[i].color.b = (tint.b / 255.0);
    gtexture->mVerts[i].color.a = (tint.a / 255.0);
  }
  glBindVertexArray(gtexture->mVAO);

#define H(_x)                                                                  \
  gtexture->mVerts[_x].pos.x, gtexture->mVerts[_x].pos.y,                      \
      gtexture->mVerts[_x].pos.z, gtexture->mVerts[_x].color.r,                \
      gtexture->mVerts[_x].color.g, gtexture->mVerts[_x].color.b,              \
      gtexture->mVerts[_x].color.a, gtexture->mVerts[_x].tex_coord.x,          \
      gtexture->mVerts[_x].tex_coord.y,

  float vertices[] = {H(0) H(1) H(2) H(3)};
  unsigned int indices[] = {
      0, 1, 2, 2, 3, 0,
  };

  glBindBuffer(GL_ARRAY_BUFFER, gtexture->mBuffers.verts);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gtexture->mBuffers.indices);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  /*
   * This function does all the shader setup work, every time, and frankly
   * shouldn't be needed. Too bad though because not having it here means
   * nothing is passed and we get a black screen? shrug
   */
  gtexture->update_shader_values();

  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
};

Shader *GLRenderer::shader_from_builder(class ShaderBuilder &builder) {
  auto glshader = new GLShader();
  int success = 0;
  char infoLog[512];

  glshader->vert = glCreateShader(GL_VERTEX_SHADER);
  auto vertsource = builder.mVertShader.c_str();
  glShaderSource(glshader->vert, 1, &vertsource, NULL);
  glCompileShader(glshader->vert);
  glGetShaderiv(glshader->vert, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(glshader->vert, 512, NULL, infoLog);
    panic("Vertex Shader Compilation failed:\n{}", infoLog);
  };

  glshader->frag = glCreateShader(GL_FRAGMENT_SHADER);
  auto fragsource = builder.mFragShader.c_str();
  glShaderSource(glshader->frag, 1, &fragsource, NULL);
  glCompileShader(glshader->frag);
  glGetShaderiv(glshader->vert, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(glshader->frag, 512, NULL, infoLog);
    panic("Fragment Shader Compilation failed:\n{}", infoLog);
  };

  glshader->program = glCreateProgram();

  glAttachShader(glshader->program, glshader->vert);
  glAttachShader(glshader->program, glshader->frag);

  glLinkProgram(glshader->program);
  glGetProgramiv(glshader->program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(glshader->program, 512, NULL, infoLog);
    panic("Shader Linkage failed:\n{}", infoLog);
  }

  glDeleteShader(glshader->vert);
  glDeleteShader(glshader->frag);

  glUseProgram(glshader->program);
  glUniform1i(0, 0);

  return glshader;
};

size_t GLRenderer::gpu_num() {
  /* Does OpenGL even have a concept of multiple GPUs like Vulkan does? lmao */
  return 1;
};

void GLRenderer::screenshot(void (*)(Image *)) {};

int GLTexture::width() { return mWidth; };
int GLTexture::height() { return mHeight; };
void GLTexture::set_filter(TextureFilter filter) {
  unsigned int f;
  switch (filter) {
  case TextureFilter::Point:
    f = GL_POINT;
    break;
  case TextureFilter::Linear:
    f = GL_LINEAR;
    break;
  };

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, f);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, f);
};
void GLTexture::set_wrap(TextureWrap wrap) {
  unsigned int w;
  switch (wrap) {
  case TextureWrap::Repeat:
    w = GL_REPEAT;
    break;
  case TextureWrap::MirrorClamp:
    println("[WARNING] TextureWrap::MirrorClamp unsupported under OpenGL, "
            "using TextureWrap::Clamp");
  case TextureWrap::Clamp:
    w = GL_CLAMP;
    break;
  case TextureWrap::MirrorRepeat:
    w = GL_MIRRORED_REPEAT;
    break;
  }
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, w);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, w);
};
void GLTexture::set_shader(class Shader *shader) {
  this->mShader = reinterpret_cast<GLShader *>(shader);
  this->update_shader_values();
};
void GLTexture::copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) {};
Image GLTexture::to_image() {
  auto data_size = mWidth * mHeight * 4;
  unsigned char *data = (unsigned char *)malloc(data_size);
  glReadPixels(0, 0, mWidth, mHeight, GL_RGBA, GL_UNSIGNED_BYTE, data);
  return Image::from_raw(mWidth, mHeight,
                         std::vector<uint8_t>(data, data + data_size));
};

void GLTexture::update_shader_values() {
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
                        (void *)offsetof(Vertex, color));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                        (void *)offsetof(Vertex, tex_coord));
  glEnableVertexAttribArray(2);

  glUniformBlockBinding(
      this->mShader->program,
      glGetUniformBlockIndex(this->mShader->program, "ProjMatrixUBO"), 2);
  glBindBuffer(GL_UNIFORM_BUFFER, this->mBuffers.matrix);
  glBufferData(GL_UNIFORM_BUFFER, sizeof(Matrix), NULL, GL_STATIC_DRAW);
  glBindBuffer(GL_UNIFORM_BUFFER, 0);
  glBindBufferRange(GL_UNIFORM_BUFFER, 2, this->mBuffers.matrix, 0,
                    sizeof(Matrix));

  glBindBuffer(GL_UNIFORM_BUFFER, this->mBuffers.matrix);
  glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Matrix),
                  &this->mProjectionMatrix);
  glBindBuffer(GL_UNIFORM_BUFFER, 0);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, this->mID);

  glUseProgram(this->mShader->program);
  glUniform1i(0, 0);
  glUniformMatrix4fv(3, 1, GL_FALSE, (float *)&this->mProjectionMatrix);
}
