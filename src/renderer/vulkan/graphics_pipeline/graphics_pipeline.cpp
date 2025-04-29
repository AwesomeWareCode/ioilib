#include "graphics_pipeline.hpp"

GraphicsPipeline *GraphicsPipeline::create(std::shared_ptr<VulkanRenderer> r) {

  GraphicsPipeline *th = new GraphicsPipeline();

  th->set_renderer(r);

  return th;
}