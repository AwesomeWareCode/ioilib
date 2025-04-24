#include "swapchain.hpp"
#include "../setup/vsetup.hpp"

VSwapchain::VSwapchain(VulkanRenderer *renderer) {
  this->mRenderer = renderer;

  // Go through the available formats and select the one that's SRGB.
  auto support = renderer->setup()->get_swapchain_capabilites(
      renderer->setup()->physical_device(), renderer->window());

  this->mFormat = support.formats()->at(0);

  for (auto format : *support.formats()) {
    if (format.format == VK_FORMAT_B8G8R8A8_SRGB &&
        format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
      this->mFormat = format;
      break;
    }
  };
}
