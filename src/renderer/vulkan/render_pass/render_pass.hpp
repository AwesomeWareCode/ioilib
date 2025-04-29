#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#ifndef RENDER_PASS_HPP
#define RENDER_PASS_HPP

class RenderPass : public HasVulkanRenderer {
  VkRenderPass mRenderPass;

protected:
  RenderPass() {};

public:
  static RenderPass *create(std::shared_ptr<VulkanRenderer> r);

  VkRenderPass inner() { return mRenderPass; }

  ~RenderPass();
};

#endif