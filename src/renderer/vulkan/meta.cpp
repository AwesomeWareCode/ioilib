#include "setup/vsetup.hpp"
#include "vulkan.hpp"

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) {
  this->mWindow = win;
  this->setup = new VSetup(this);
}

void VulkanRenderer::init_swapchain() {}
