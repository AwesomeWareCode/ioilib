#include "opengl.hpp"
#include "glad.h"
#include "ioilib/types.hpp"
#include <cstdlib>
#include <cstring>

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

  glEnable(GL_TEXTURE_2D);
};
GLRenderer::~GLRenderer() {};

void GLRenderer::begin_rendering() {
  mWindow->gl_make_current();
  glBegin(GL_QUADS);
};
void GLRenderer::end_rendering() {
  glEnd();
  mWindow->gl_swap_buffers();
};

void GLRenderer::begin_texture_render(Texture *target) {};
void GLRenderer::end_texture_render() {};

void GLRenderer::set_shader(Shader *shader) {};
void GLRenderer::reset_shader() {};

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

  auto tex = load_texture_blank_ex(imWidth, imHeight,
                                   imWidth * imHeight * 4 * sizeof(uint8_t),
                                   TextureFormat::R8G8B8A8_SRGB);

  update_texture(tex, imageData);

  tex->set_shader(default_shader());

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
  unsigned char *data = (unsigned char *)malloc(sizeof(length));
  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);
  return new GLTexture(id, width, height, data, length);
};
void GLRenderer::update_texture(Texture *texture, std::vector<uint8_t> data) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(texture);
  memcpy(gtexture->mData, data.data(), gtexture->mLength);

  glBindTexture(GL_TEXTURE_2D, gtexture->mID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, gtexture->mWidth, gtexture->mHeight,
               0, GL_RGBA, GL_UNSIGNED_BYTE, gtexture->mData);
};
void GLRenderer::draw_texture_opt(TextureOptions options) {
  GLTexture *gtexture = reinterpret_cast<GLTexture *>(options.texture);

  glBindTexture(GL_TEXTURE_2D, gtexture->mID);
  glTexCoord2f(0.0, 1.0);
  glVertex2f(-1.0, -1.0);
  glTexCoord2f(1.0, 1.0);
  glVertex2f(1.0, -1.0);
  glTexCoord2f(1.0, 0.0);
  glVertex2f(1.0, 1.0);
  glTexCoord2f(0.0, 0.0);
  glVertex2f(-1.0, 1.0);
};
Shader *GLRenderer::shader_from_builder(class ShaderBuilder &builder) {
  return NULL;
};

size_t GLRenderer::gpu_num() {
  /* Does OpenGL even have a concept of multiple GPUs like Vulkan does? lmao */
  return 1;
};

void GLRenderer::screenshot(void (*)(Image *)) {};

int GLTexture::width() { return mWidth; };
int GLTexture::height() { return mHeight; };
void GLTexture::set_filter(TextureFilter filter) {};
void GLTexture::set_wrap(TextureWrap wrap) {};
void GLTexture::set_shader(class Shader *shader) {};
void GLTexture::copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) {};
Image GLTexture::to_image() {
  auto data_size = mWidth * mHeight * 4;
  unsigned char *data = (unsigned char *)malloc(data_size);
  glReadPixels(0, 0, mWidth, mHeight, GL_RGBA, GL_UNSIGNED_BYTE, data);
  return Image::from_raw(mWidth, mHeight,
                         std::vector<uint8_t>(data, data + data_size));
};
