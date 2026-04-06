#include "glad.h"
#include "ioilib/types.hpp"
#include "opengl.hpp"
#include <ioilib/utils/panic.hpp>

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

  GLTexture *glt = reinterpret_cast<GLTexture *>(
      this->load_texture_blank(win->width(), win->height()));
  glt->setup_framebuffer();
  mFramebuffers.push_back(glt);
  printf("pushed back %p\n", glt);
};
GLRenderer::~GLRenderer() {
  /* The window and the shader have a seperate lifetime so we don't delete them
     here, and thus until I add anything else here we're empty. */
};

void GLRenderer::begin_rendering() {
  mWindow->gl_make_current();
  auto fb = mFramebuffers[mFramebuffers.size() - 1];
  if (!fb->has_framebuffer()) [[unlikely]] {
    panic("Trying to render to texture that was never transformed into a valid "
          "framebuffer.");
  }

  glBindFramebuffer(GL_FRAMEBUFFER, fb->framebuffer());
  glViewport(0, 0, fb->width(), fb->height());
  glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, fb->framebuffer(),
                       0);
};
void GLRenderer::end_rendering() {
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  Texture *tex;
  if (this->mFramebuffers.size() >= 1 && (tex = this->mFramebuffers[0])) {
    GLTexture *gtexture = reinterpret_cast<GLTexture *>(tex);
    this->draw_texture(tex, tex->bounding_box(), tex->bounding_box(),
                       Color::white());
  } else {
    panic("No valid framebuffers to render to");
  }

  mWindow->gl_swap_buffers();
};

void GLRenderer::begin_texture_render(Texture *target) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(target);
  if (!gtexture->has_framebuffer()) {
    gtexture->setup_framebuffer();
  }
  this->mFramebuffers.push_back(gtexture);

  glBindFramebuffer(GL_FRAMEBUFFER, gtexture->framebuffer());
  glViewport(0, 0, gtexture->width(), gtexture->height());
  glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                       gtexture->framebuffer(), 0);
};
void GLRenderer::end_texture_render() {
  auto tex = this->mFramebuffers[this->mFramebuffers.size() - 1];
  this->mFramebuffers.pop_back();
  this->draw_texture(tex, tex->bounding_box(), tex->bounding_box(),
                     Color::white());
};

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
