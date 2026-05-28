#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include "vkcmd.hpp"

void flushRenderPass(VulkanRenderer *renderer, draw_texture_state *state);
void deleteDrawTextureState(class draw_texture_state *);

void VulkanRenderer::execute_draw_commands() {
  auto drawTexState = create_draw_texture_state();
  bool updateTextureMissed = false;
  bool doingPolyDraw = false;

  mCommandBufferMutex.lock();
  for (VRC cmd : mCommands) {
    switch (cmd.type) {
    case VRC::Type::ClearBackground: {
      clear_command_execute(cmd);
      break;
    }
    case VRC::Type::DrawTexture: {
      draw_texture_command_execute(cmd, drawTexState);
      break;
    }
    case VRC::Type::Screenshot: {
      screenshot_command_execute(cmd);
      break;
    }
    case VRC::Type::DrawPolygon: {
      draw_polygon_command_execute(cmd, drawTexState);
      break;
    }
    default: {
      break;
    }
    };
  }
  mCommandBufferMutex.unlock();

  flushRenderPass(this, drawTexState);
  deleteDrawTextureState(drawTexState);
}

void VulkanRenderer::execute_meta_commands() {
  mCommandBufferMutex.lock();
  for (VRC cmd : mCommands) {
    switch (cmd.type) {
    case VRC::Type::UpdateTexture: {
      update_texture_command_execute(cmd);
      break;
    }
    default: {
      break;
    }
    };
  }
  mCommandBufferMutex.unlock();
  image_copy_command_execute();
}
