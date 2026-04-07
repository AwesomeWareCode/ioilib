
#include "glad/glad.h"
#include "opengl.hpp"
#include <ioilib/utils/panic.hpp>
#include <ioilib/utils/print.hpp>
#include <math.h>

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
#ifdef IOILIB_WEB
  id = glCreateTexture();
#else
  glGenTextures(1, &id);
#endif

  glBindTexture(GL_TEXTURE_2D, id);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);

  auto t = new GLTexture(id, width, height, data, length);

#ifdef IOILIB_WEB
  t->mVAO = glCreateVertexArray();
  for (int i = 0; i < (sizeof(t->mBuffers.buffers) / sizeof(unsigned int));
       i++) {
    t->mBuffers.buffers[i] = glCreateBuffer();
  }
#else
  glGenVertexArrays(1, &t->mVAO);
  glGenBuffers((sizeof(t->mBuffers.buffers) / sizeof(unsigned int)),
               t->mBuffers.buffers);
#endif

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

  gtexture->mPos[0].x = (float)(dx - ox);
  gtexture->mPos[0].y = (float)(dy - oy);
  gtexture->mPos[1].x = (float)((dx + dw) - ox);
  gtexture->mPos[1].y = (float)(dy - oy);
  gtexture->mPos[3].x = (float)(dx - ox);
  gtexture->mPos[3].y = (float)((dy + dh) - oy);
  gtexture->mPos[2].x = (float)((dx + dw) - ox);
  gtexture->mPos[2].y = (float)((dy + dh) - oy);

  gtexture->mVerts[0].pos = gtexture->mPos[0];
  gtexture->mVerts[1].pos = gtexture->mPos[1];
  gtexture->mVerts[2].pos = gtexture->mPos[2];
  gtexture->mVerts[3].pos = gtexture->mPos[3];

  // color
  for (int i = 0; i < 4; i++) {
    gtexture->mVerts[i].color.r = (tint.r / 255.0);
    gtexture->mVerts[i].color.g = (tint.g / 255.0);
    gtexture->mVerts[i].color.b = (tint.b / 255.0);
    gtexture->mVerts[i].color.a = (tint.a / 255.0);
  }

  glBindVertexArray(gtexture->mVAO);

  /* reset projection matrix */
  gtexture->mProjectionMatrix = {1.0, 0.0,  0.0, 0.0, // 1. column
                                 0.0, -1.0, 0.0, 0.0, // 2. column
                                 0.0, 0.0,  1.0, 0.0, // 3. column
                                 0.0, 0.0,  0.0, 1.0};

  if (opts.flippedX) {
    gtexture->mProjectionMatrix.m0 = -1.0;
    gtexture->mVerts[1].tex_coord.x = sx;
    gtexture->mVerts[0].tex_coord.x = sx + sw;
    gtexture->mVerts[3].tex_coord.x = sx + sw;
    gtexture->mVerts[2].tex_coord.x = sx;
  }

  if (opts.rotation) {
    float c = cos(opts.rotation);
    float s = sin(opts.rotation);
    gtexture->mProjectionMatrix.m0 = c;
    gtexture->mProjectionMatrix.m1 = -s;
    gtexture->mProjectionMatrix.m4 = s;
    gtexture->mProjectionMatrix.m5 = c;
  }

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

  /* opengl decides that framebuffers and only framebuffers should be rendered
   * to upside down. This is Dumb. So in addition to flipping the coordinates if
   * flippedY is set, flip them if we're drawing a render texture. */
  if (gtexture->has_framebuffer() || opts.flippedY) {
    gtexture->mProjectionMatrix.m5 = 1.0;
  }

  /*
   * This function does all the shader setup work, every time, and frankly
   * shouldn't be needed. Too bad though because not having it here means
   * nothing is passed and we get a black screen? shrug
   */
  gtexture->update_shader_values();

  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
};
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
#ifdef IOILIB_WEB
#define PTR(x) x
#else
#define PTR(x) (void *)x
#endif

  /*  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, 0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
                        PTR(offsetof(Vertex, color)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                        PTR(offsetof(Vertex, tex_coord)));
  glEnableVertexAttribArray(2);
   */

  glBindBuffer(GL_ARRAY_BUFFER, this->mBuffers.verts);
  glVertexAttribPointer(
      glGetAttribLocation(this->mShader->program, "inPosition"), 3, GL_FLOAT,
      GL_FALSE, stride, 0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(glGetAttribLocation(this->mShader->program, "inColor"),
                        4, GL_FLOAT, GL_FALSE, stride,
                        PTR(offsetof(Vertex, color)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(
      glGetAttribLocation(this->mShader->program, "inTexCoord"), 2, GL_FLOAT,
      GL_FALSE, stride, PTR(offsetof(Vertex, tex_coord)));
  glEnableVertexAttribArray(2);

  auto placeholder =
      glGetUniformBlockIndex(this->mShader->program, "UniformBufferObject");
  if (placeholder != -1) {
    println("UniformBufferObject: {}", placeholder);
    glUniformBlockBinding(this->mShader->program, placeholder, 1);
    glBindBuffer(GL_UNIFORM_BUFFER, this->mBuffers.matrix);
#ifndef IOILIB_WEB
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Matrix), NULL, GL_STATIC_DRAW);
#endif
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Matrix),
                    &this->mProjectionMatrix);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    glBindBufferRange(GL_UNIFORM_BUFFER, 1, this->mBuffers.matrix, 0,
                      sizeof(Matrix));
  }
  placeholder = glGetUniformBlockIndex(this->mShader->program, "ProjMatrixUBO");
  if (placeholder != -1) {
    glUniformBlockBinding(this->mShader->program, placeholder, 2);
    glBindBuffer(GL_UNIFORM_BUFFER, this->mBuffers.matrix);
#ifndef IOILIB_WEB
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Matrix), NULL, GL_STATIC_DRAW);
#endif
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Matrix),
                    &this->mProjectionMatrix);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    glBindBufferRange(GL_UNIFORM_BUFFER, 2, this->mBuffers.matrix, 0,
                      sizeof(Matrix));
  }

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, this->mID);

  glUseProgram(this->mShader->program);
  glUniform1i(0, 0);

#ifdef IOILIB_WEB
  glUniformMatrix4fv(
      glGetUniformBlockIndex(this->mShader->program, "ProjMatrixUBO"), 1,
      GL_FALSE, (float *)&this->mProjectionMatrix);
#else
  glUniformMatrix4fv(3, 1, GL_FALSE, (float *)&this->mProjectionMatrix);
#endif
}
