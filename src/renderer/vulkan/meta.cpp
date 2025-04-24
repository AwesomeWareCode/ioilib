#include "setup/vsetup.hpp"
#include "swapchain/swapchain.hpp"
#include "vulkan.hpp"

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) {
  this->mWindow = win;
  this->mSetup = new VSetup(this);
  this->mSwapchain = new VSwapchain(this);
}

void VulkanRenderer::init_swapchain() {}
