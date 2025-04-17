#include "renderer.hpp"
#include <cstdint>

int64_t VulkanRenderer::fps() { return this->mFPS; };
void VulkanRenderer::set_target_fps(int64_t fps) {
  throw std::runtime_error("vulkan renderer doesn't implement set_target_fps");
};
