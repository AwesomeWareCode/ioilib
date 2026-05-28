
#include "glad/glad.h"
#include "ioilib/types.hpp"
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
};
void GLRenderer::reset_shader() { this->set_shader(default_shader()); };

void GLRenderer::clear_background(Color color) {
  glClearColor(color.r / 255., color.g / 255., color.b / 255., color.a / 255.);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
};
int64_t GLRenderer::fps() { return mFPS; };
void GLRenderer::set_target_fps(int64_t fps) { mMaxTime = 1.0 / (double)fps; };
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
  float dstWidth, dstHeight;

  if (mFramebuffers.size() >= 1) {
    auto fb = mFramebuffers[mFramebuffers.size() - 1];
    dstWidth = (float)fb->width() / 2.0;
    dstHeight = (float)fb->height() / 2.0;
  } else {
    dstWidth = (float)mWindow->width() / 2.0;
    dstHeight = (float)mWindow->height() / 2.0;
  }

  glBegin(GL_TRIANGLES);

  for (auto vec : vecs) {
    glColor3f(vec.color.r, vec.color.g, vec.color.b);
    glVertex2f(vec.vec.x / dstWidth, vec.vec.y / dstHeight);
  }

  glEnd();
};
