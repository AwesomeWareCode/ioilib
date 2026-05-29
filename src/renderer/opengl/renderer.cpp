
#include "glad/glad.h"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "opengl.hpp"
#include <cmath>
#include <ioilib/utils/panic.hpp>

GLRenderer::GLRenderer(WindowWithGL *win, bool *avail) : mWindow(win) {
  if (!win->gl_setup()) {
    *avail = false;
    return;
  } else {
    *avail = true;
  }

#ifndef IOILIB_WEB
  if (gladLoadGL() == 0) {
    printf("Failed to initialize OpenGL context\n");
    *avail = false;
    return;
  }
  printf("Loaded OpenGL %d.%d\n", GLVersion.major, GLVersion.minor);
#endif

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glGenVertexArrays(1, &mVAO);
  glGenBuffers((sizeof(mBuffers.buffers) / sizeof(unsigned int)),
               mBuffers.buffers);

  this->set_shader(this->default_shader());
};
GLRenderer::~GLRenderer() {
  /* The window and the shader have a seperate lifetime so we don't delete them
     here, and thus until I add anything else here we're empty. */
};

void GLRenderer::begin_rendering() {
  this->mFrameTimer = std::chrono::high_resolution_clock::now();

  mWindow->gl_make_current();

  // clear the screen
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
};
void GLRenderer::end_rendering() {
  // glBindFramebuffer(GL_FRAMEBUFFER, 0);

  // Texture *tex;
  // if (this->mFramebuffers.size() >= 1 && (tex = this->mFramebuffers[0])) {
  //   GLTexture *gtexture = reinterpret_cast<GLTexture *>(tex);
  //   this->draw_texture(tex, tex->bounding_box(), tex->bounding_box(),
  //                      Color::white());
  // } else {
  //   panic("No valid framebuffers to render to");
  // }

  auto now = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> diff = now - mFrameTimer;

  while (diff.count() <= mMaxTime) {
    now = std::chrono::high_resolution_clock::now();
    diff = now - mFrameTimer;
  }

  this->mFPS = roundf((1.0 / diff.count()) * 10.0) / 10.0;

  mWindow->gl_swap_buffers();
};

void GLRenderer::begin_texture_render(Texture *target) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(target);
  if (!gtexture->has_framebuffer()) {
    gtexture->setup_framebuffer();
  }
  this->mFramebuffers.push_back(gtexture);

  glBindFramebuffer(GL_FRAMEBUFFER, gtexture->framebuffer());
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         gtexture->mID, 0);
  glViewport(0, 0, gtexture->width(), gtexture->height());
  GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
  glDrawBuffers(1, DrawBuffers);

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    // panic("framebuffer incomplete: {}", glGetError());
  }
};
void GLRenderer::end_texture_render() {
  this->mFramebuffers.pop_back();
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, mWindow->width(), mWindow->height());
};

void GLRenderer::set_shader(Shader *shader) {
  this->mShader = reinterpret_cast<GLShader *>(shader);
  this->update_shader_values();
};
void GLRenderer::reset_shader() { this->set_shader(default_shader()); };

void GLRenderer::clear_background(Color color) {
  glClearColor(color.r / 255., color.b / 255., color.g / 255., color.a / 255.);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
};
int64_t GLRenderer::fps() { return mFPS; };
void GLRenderer::set_target_fps(int64_t fps) { mMaxTime = 1.0 / (double)fps; };

void GLRenderer::update_shader_values() {
#define PTR(x) (void *)x

  glBindBuffer(GL_ARRAY_BUFFER, this->mBuffers.verts);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, 0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
                        PTR(offsetof(Vertex, color)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                        PTR(offsetof(Vertex, tex_coord)));
  glEnableVertexAttribArray(2);

  auto placeholder =
      glGetUniformBlockIndex(this->mShader->program, "UniformBufferObject");
  if (placeholder != -1) {
    glUniformBlockBinding(this->mShader->program, placeholder, 1);
    glBindBuffer(GL_UNIFORM_BUFFER, this->mBuffers.matrix);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Matrix), NULL, GL_STATIC_DRAW);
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
    glBufferData(GL_UNIFORM_BUFFER, sizeof(Matrix), NULL, GL_STATIC_DRAW);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(Matrix),
                    &this->mProjectionMatrix);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    glBindBufferRange(GL_UNIFORM_BUFFER, 2, this->mBuffers.matrix, 0,
                      sizeof(Matrix));
  }

  glUseProgram(this->mShader->program);
  glUniform1i(0, 0);

  glUniformMatrix4fv(3, 1, GL_FALSE, (float *)&this->mProjectionMatrix);
}

Texture *GLRenderer::load_texture_from_image(Image image) {
  uint32_t imWidth = image.width();
  uint32_t imHeight = image.height();

  std::vector<uint8_t> imageData = image.as_slice();

  GLTexture *tex = reinterpret_cast<GLTexture *>(load_texture_blank_ex(
      imWidth, imHeight, imWidth * imHeight * 4 * sizeof(uint8_t),
      TextureFormat::R8G8B8A8_SRGB));

  update_texture(tex, imageData);

  glBindVertexArray(tex->mVAO);

  tex->update_shader_values();

  return tex;
};

void GLRenderer::draw_polygon(std::vector<Renderer::PolygonDrawPoint> vecs,
                              std::vector<uint16_t> indices) {
  float dstWidth;
  float dstHeight;

  if (mFramebuffers.size() >= 1) {
    auto fb = mFramebuffers[mFramebuffers.size() - 1];
    dstWidth = (float)fb->width() / 2.0;
    dstHeight = (float)fb->height() / 2.0;
  } else {
    dstWidth = (float)mWindow->width() / 2.0;
    dstHeight = (float)mWindow->height() / 2.0;
  }
  std::vector<float> vertices;
  for (auto vec : vecs) {
    // xyz
    vertices.push_back((vec.vec.x / dstWidth) - 1.0);
    vertices.push_back(((vec.vec.y) / dstHeight) - 1.0);
    vertices.push_back(0);
    // rgba
    vertices.push_back((vec.color.b / 255.0));
    vertices.push_back((vec.color.r / 255.0));
    vertices.push_back((vec.color.g / 255.0));
    vertices.push_back((vec.color.a / 255.0));
    // "tex coords"
    vertices.push_back((vec.vec.x / dstWidth) - 1.0);
    vertices.push_back(((vec.vec.y) / dstHeight) - 1.0);
  }

  glBindTexture(GL_TEXTURE_2D, -1);

  glBindVertexArray(mVAO);

  glBindBuffer(GL_ARRAY_BUFFER, mBuffers.verts);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
               vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mBuffers.indices);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(std::uint16_t),
               indices.data(), GL_STATIC_DRAW);

  update_shader_values();

  glDrawElements(GL_TRIANGLES, vertices.size(), GL_UNSIGNED_SHORT, 0);
};
