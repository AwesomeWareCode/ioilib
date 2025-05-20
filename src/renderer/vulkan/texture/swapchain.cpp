#include "../setup/vsetup.hpp"
#include "ioilib/types.hpp"
#include "texture.hpp"
#include <cstdint>
#include <cstdlib>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

Swapchain *Swapchain::create(std::shared_ptr<VulkanRenderer> renderer) {
  Swapchain *th = new Swapchain();

  th->set_renderer(renderer);

  auto setup = th->renderer()->setup();
  auto device = setup->physical_device();
  auto logical_device = th->renderer()->setup()->logical_device();

  auto support = setup->get_swapchain_capabilites(device, renderer->window());
  auto families = setup->get_queue_families(device);

  auto capabilities = support.capabilities();

  // Go through the available formats and select the one that's SRGB.
  if (support.formats()->size() < 0) {
    panic("No supported formats");
  }
  th->mFormat = support.formats()->at(0);
  for (auto format : *support.formats()) {
    if (format.format == VK_FORMAT_B8G8R8A8_UINT) {
      th->mFormat = format;
      break;
    }
  };

  // what most people know as turning vsync on
  th->mMode = VK_PRESENT_MODE_FIFO_KHR;

  // if it's off, try to change that.
  if (!renderer->window()->flags().vsyncHint) {
    // We want the present mode to be Mailbox KHR. But we might have to use FIFO
    // KHR because *checks notes* oh it's NVIDIA's Linux drivers. Ok. Thanks
    // NVIDIA. Fuck you too.
    th->mMode = VK_PRESENT_MODE_FIFO_KHR;
    for (auto mode : *support.present_modes()) {
      if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
        th->mMode = mode;
        break;
      }
    };
  }

  th->mSwapExtent = (VkExtent2D){
      .width = (uint32_t)th->renderer()->window()->width(),
      .height = (uint32_t)th->renderer()->window()->height(),
  };

  VkSwapchainCreateInfoKHR createInfo{
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = th->renderer()->window()->vk_surface(),
      .minImageCount = capabilities->minImageCount,
      .imageFormat = th->mFormat.format,
      .imageColorSpace = th->mFormat.colorSpace,
      .imageExtent = th->mSwapExtent,
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                    VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                    VK_IMAGE_USAGE_SAMPLED_BIT,
      // th is how we specify no transformation.
      .preTransform = capabilities->currentTransform,
      .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = th->mMode,
      .clipped =
          true, // we don't care about the color of pixels that are obscured.

  };

  // The graphics queue family can be the same, or different from, the
  // presentation queue. We wanna setup the swapchain appropriately.
  if (families.graphicsFamily != families.presentFamily) {
    createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    createInfo.queueFamilyIndexCount = 2;
    uint32_t indices[] = {families.graphicsFamily.value(),
                          families.presentFamily.value()};
    createInfo.pQueueFamilyIndices = indices;
  } else {
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.queueFamilyIndexCount = 0;
    createInfo.pQueueFamilyIndices = nullptr;
  }

  VkResult result;
  if ((result = vkCreateSwapchainKHR(logical_device, &createInfo, nullptr,
                                     &th->mSwapchain)) != VK_SUCCESS) {
    panic("failed to create swap chain! {}", string_VkResult(result));
  }

  uint32_t imageCount;
  vkGetSwapchainImagesKHR(logical_device, th->mSwapchain, &imageCount, nullptr);

  VkImage *tempImages = (VkImage *)malloc(imageCount * sizeof(VkImage));
  vkGetSwapchainImagesKHR(logical_device, th->mSwapchain, &imageCount,
                          tempImages);

  auto w = renderer->window();
  for (int i = 0; i < imageCount; i++) {
    th->mImages.push_back(new VulkanTexture(th->renderer(), tempImages[i],
                                            Vec2(w->width(), w->height()),
                                            th->mFormat.format));
  }
  return th;
}

Swapchain::~Swapchain() {
  auto logical_device = renderer()->setup()->logical_device();

  vkDestroySwapchainKHR(logical_device, mSwapchain, nullptr);
}