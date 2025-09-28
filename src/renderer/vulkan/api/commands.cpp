#include "../vulkan.hpp"
#include "vkcmd.hpp"

void flushRenderPass(VulkanRenderer *renderer, draw_texture_state *state);

void VulkanRenderer::execute_commands() {
  auto drawTexState = create_draw_texture_state();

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
    case VRC::Type::UpdateTexture: {
      update_texture_command_execute(cmd);
      break;
    }
    default: {
      break;
    }
    };
  }

  flushRenderPass(this, drawTexState);

  mCommands.resize(0);
}
