#include "ioilib/utils/print.hpp"
#include "vulkan.hpp"

int64_t VulkanRenderer::fps() { return mFPS; };
void VulkanRenderer::set_target_fps(int64_t fps) {
  mMaxTime = 1.0 / (double)fps;
};
