#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef GRAPHICS_PIPELINE_HPP
#define GRAPHICS_PIPELINE_HPP

class GraphicsPipeline : public HasVulkanRenderer {
protected:
  GraphicsPipeline() {};

public:
  static GraphicsPipeline *create(std::shared_ptr<VulkanRenderer> r);
};

#endif