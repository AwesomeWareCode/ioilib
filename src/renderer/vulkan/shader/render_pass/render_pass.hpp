#include "../../setup/vsetup.hpp"
#include "../../vulkan.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

#pragma once

class RenderPass : public HasVulkanRenderer {
  VkRenderPass mRenderPass;

protected:
  RenderPass() {};

public:
  static RenderPass *create(std::shared_ptr<VulkanRenderer> r, VkFormat format);

  VkRenderPass inner() { return mRenderPass; }

  ~RenderPass();
};
