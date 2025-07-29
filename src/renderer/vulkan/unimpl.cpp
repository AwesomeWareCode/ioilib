#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "vulkan.hpp"
#include <stdexcept>

int64_t VulkanRenderer::fps() { return mFPS; };
void VulkanRenderer::set_target_fps(int64_t fps) { println("set_target_fps"); };
