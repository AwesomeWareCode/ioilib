#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include "vulkan.hpp"
#include <stdexcept>

int64_t VulkanRenderer::fps() { return mFPS; };
void VulkanRenderer::set_target_fps(int64_t fps) { println("set_target_fps"); };

void VulkanRenderer::draw_text(std::string text, int posX, int posY,
                               int fontSize, Color color) {
  println("draw_text");
};
int VulkanRenderer::measure_text(std::string text, int fontSize) {
  println("measure_text");
  return 0;
};
