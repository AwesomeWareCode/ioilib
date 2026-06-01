#include "../../texture/texture.hpp"
#include "../../vulkan.hpp"
#include "../vkcmd.hpp"
#include "ioilib/utils/print.hpp"
#include <list>

class draw_texture_state {
public:
  VulkanTexture *curTexture = nullptr;
  VulkanTexture *curDestTexture = nullptr;
  VulkanShader *curShader = nullptr;
  bool inTextureDraw = false;
  std::list<VulkanTexture *> textureBuffer;
};

class draw_texture_state *create_draw_texture_state() {
  return new draw_texture_state();
};

static void flushTextures(VulkanRenderer *renderer, draw_texture_state *state) {
  for (auto tex : state->textureBuffer) {
    auto vtex = reinterpret_cast<VulkanTexture *>(tex);
    vtex->draw_quads(renderer);
    vtex->reset_verts();
  }
  state->textureBuffer.erase(state->textureBuffer.begin(),
                             state->textureBuffer.end());
};

void flushRenderPass(VulkanRenderer *renderer, draw_texture_state *state) {
  if (state->inTextureDraw) [[likely]] {
    flushTextures(renderer, state);
    renderer->end_tex_render_pass();
    state->inTextureDraw = false;
  }
};

void VulkanRenderer::draw_texture_command_execute(
    VRC cmd, struct draw_texture_state *state) {

  auto texture = cmd.variant.b.opts.texture;
  auto destImage = reinterpret_cast<VulkanTexture *>(cmd.dstTexture);

  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);

  if (!state->curShader) {
    state->curShader = vtexture->mShader;
    set_shader_pipeline(vtexture->mShader);
  }

  // if (!state->curDestTexture) {
  //   state->curDestTexture = destImage;
  // }

  if (!mPFNvkCmdBeginRenderingKHR) [[unlikely]] {
    if (destImage != state->curDestTexture) {
      flushRenderPass(this, state);
    }
  }

  if (vtexture->mShader == nullptr) [[unlikely]] {
    vtexture->draw_blit(this, cmd.variant.b.opts, destImage);
  } else [[likely]] {
    if (destImage != state->curDestTexture) {
      flushRenderPass(this, state);

      start_tex_render_pass(destImage);

      state->inTextureDraw = true;

      if (state->curDestTexture != destImage) {
        state->curDestTexture = destImage;
      }
    }

    if (state->curShader != vtexture->mShader) [[unlikely]] {
      state->curShader = vtexture->mShader;
      flushTextures(this, state);
      set_shader_pipeline(vtexture->mShader);
    }

    vtexture->push_quads(this, cmd.variant.b.opts, destImage);
    if (vtexture != state->curTexture) {
      state->curTexture = vtexture;
      state->textureBuffer.push_back(vtexture);
    }
  }
}

void VulkanRenderer::draw_polygon_command_execute(
    VRC cmd, struct draw_texture_state *state) {

  println("[WARNING] Polygon drawing known to be broken on vulkan backend. If "
          "you want to draw shapes, maunally set IOILIB_BACKEND to opengl "
          "(where it's also broken...)");

  auto destImage = reinterpret_cast<VulkanTexture *>(cmd.dstTexture);

  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(mDummyTexture);

  if (!state->curShader) {
    state->curShader = vtexture->mShader;
    set_shader_pipeline(vtexture->mShader);
  }

  if (!mPFNvkCmdBeginRenderingKHR) [[unlikely]] {
    if (destImage != state->curDestTexture) {
      flushRenderPass(this, state);
    }
  }

  if (destImage != state->curDestTexture) {
    flushRenderPass(this, state);

    start_tex_render_pass(destImage);

    state->inTextureDraw = true;

    if (state->curDestTexture != destImage) {
      state->curDestTexture = destImage;
    }
  }

  if (state->curShader != vtexture->mShader) [[unlikely]] {
    state->curShader = vtexture->mShader;
    flushTextures(this, state);
    set_shader_pipeline(vtexture->mShader);
  }

  float dstWidth = cmd.dstTexture->width() / 2.;
  float dstHeight = cmd.dstTexture->height() / 2.;

  std::vector<Vertex> vertices;
  for (auto vec : *cmd.variant.e.vecs) {
    auto placeholder = Vertex(
        Vec3((vec.vec.x / dstWidth) - 1.0, ((vec.vec.y) / dstHeight) - 1.0, 0),
        Color::white(), Vec2(0, 0)
        //
    );
    // placeholder.color.r = vec.color.r / 255.;
    // placeholder.color.g = vec.color.g / 255.;
    // placeholder.color.b = vec.color.b / 255.;
    // placeholder.color.a = vec.color.a / 255.;
    vertices.push_back(placeholder);
  }

  vtexture->reset_verts();
  vtexture->push_verts(this, vertices, *cmd.variant.e.indices);
  if (vtexture != state->curTexture) {
    state->curTexture = vtexture;
    state->textureBuffer.push_back(vtexture);
    flushTextures(this, state);
  }
}

void deleteDrawTextureState(class draw_texture_state *drawTexState) {
  delete drawTexState;
}
