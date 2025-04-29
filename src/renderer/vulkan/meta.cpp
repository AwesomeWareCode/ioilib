#include "graphics_pipeline/graphics_pipeline.hpp"
#include "imageview/imageview.hpp"
#include "setup/vsetup.hpp"
#include "swapchain/swapchain.hpp"
#include "vulkan.hpp"
#include <cassert>
#include <memory>
#include <vector>

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) { this->mWindow = win; }

void VulkanRenderer::init() {
  std::shared_ptr<VulkanRenderer> th = std::make_shared<VulkanRenderer>(*this);

  th->mSetup = VSetup::create(th);

  th->mSwapchain = Swapchain::create(th);

  th->mImageViews = std::vector<ImageView *>();
  auto swapImages = th->mSwapchain->images_mut();
  auto format = th->mSwapchain->format();
  for (size_t i = 0; i < swapImages->size(); i++) {
    auto img = ImageView::create(th, &swapImages->at(i), format);
    th->mImageViews.push_back(img);
  }

  th->mGraphicsPipeline = GraphicsPipeline::create(th);
}

VulkanRenderer::~VulkanRenderer() { panic("renderer dropped!"); }