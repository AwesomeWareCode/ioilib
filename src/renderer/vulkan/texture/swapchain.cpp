#include "../command_pool/command_pool.hpp"
#include "ioilib/utils/print.hpp"
#include "texture.hpp"
#include <cstddef>
#include <cstdint>
#include <vulkan/vulkan_core.h>

// function pointers for the stuff that replaces if else.
VkSwapchainCreateInfoKHR (*createInfoFunc)(Swapchain *th, uint32_t width,
                                           uint32_t height) =
    Swapchain::create_info_func_init;
VkSurfaceFormatKHR (*formatFunc)(VSetup::SwapchainCapabilities *capabilities) =
    Swapchain::format_func_init;

VkSwapchainCreateInfoKHR _createInfo;
VkSurfaceFormatKHR _format;

Swapchain *Swapchain::create(VulkanRenderer *renderer) {
  Swapchain *th = new Swapchain(renderer);

  auto setup = renderer->setup();
  auto device = setup->physical_device();
  auto window = renderer->window();

  auto families = setup->get_queue_families(window, device);
  auto support = setup->get_swapchain_capabilites(device, window, families);
  if (!support.valid()) {
    panic("Unknown swapchain capabilities, this device should not be rendered "
          "to but is set to be rendered to anyways?");
  }

  auto width = window->width();
  auto height = window->height();

  auto logical_device = setup->logical_device();

  // get the format. will find the format when it's run first, otherwise will
  // return the format it already has.
  th->mFormat = formatFunc(&support);

  // handle vsync.
  // we cannot put this within a function pointer because the user
  // might toggle this.
  th->mMode = VK_PRESENT_MODE_FIFO_KHR;
  if (!window->flags().vsyncHint) {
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

  // get the creation info for the swapchain
  // caches it on first run and changes the cached result on subsequent runs.
  VkSwapchainCreateInfoKHR createInfo = create_info_func_init(th, width, height);

  VkResult result;
  VK_CMD(vkCreateSwapchainKHR(logical_device, &createInfo, nullptr,
                              &th->mSwapchain));

  uint32_t imageCount;
  VK_CMD(vkGetSwapchainImagesKHR(logical_device, th->mSwapchain, &imageCount,
                                 NULL));
  VkImage *tempImages =
      (VkImage *)malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkImage));
  VK_CMD(vkGetSwapchainImagesKHR(logical_device, th->mSwapchain, &imageCount,
                                 tempImages));

  for (int i = 0; i < imageCount; i++) {
    th->mImages[i] = new VulkanTexture(th->mRenderer, tempImages[i],
                                       Vec2(width, height), th->mFormat.format);
  }

  return th;
}

Swapchain::~Swapchain() {
  auto logical_device = mRenderer->setup()->logical_device();

  vkDestroySwapchainKHR(logical_device, mSwapchain, nullptr);
}

VkSwapchainCreateInfoKHR Swapchain::create_info_func_init(Swapchain *th,
                                                          uint32_t width,
                                                          uint32_t height) {
  th->mSwapExtent = (VkExtent2D){
      .width = width,
      .height = height,
  };

  auto renderer = th->mRenderer;
  auto window = renderer->window();
  auto setup = renderer->setup();
  auto device = setup->physical_device();
  auto families = setup->get_queue_families(window, device);
  auto support =
      setup->get_swapchain_capabilites(device, renderer->window(), families);

  if (!support.valid()) {
    panic("Unknown swapchain capabilities, this device should not be rendered "
          "to but is set to be rendered to anyways?");
  }

  auto capabilities = support.capabilities();

  VkSwapchainCreateInfoKHR createInfo{
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = window->vk_surface(),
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

  if (families.graphicsFamily.has_value()) {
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
  } else if (families.presentFamily.has_value()) {
    createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    createInfo.queueFamilyIndexCount = 1;
    createInfo.pQueueFamilyIndices = &families.presentFamily.value();
  } else {
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.queueFamilyIndexCount = 0;
    createInfo.pQueueFamilyIndices = nullptr;
  }

  _createInfo = createInfo;

  createInfoFunc = create_info_func_get;
  return _createInfo;
};

VkSwapchainCreateInfoKHR Swapchain::create_info_func_get(Swapchain *th,
                                                         uint32_t width,
                                                         uint32_t height) {
  th->mSwapExtent = (VkExtent2D){
      .width = width,
      .height = height,
  };

  _createInfo.imageExtent = th->mSwapExtent;

  return _createInfo;
}

VkSurfaceFormatKHR
Swapchain::format_func_init(VSetup::SwapchainCapabilities *capabilities) {
  auto formats = capabilities->formats();
  // Go through the available formats and select the one that's SRGB.
  if (formats->size() < 0) {
    panic("No supported formats");
  }
  _format = formats->at(0);
  for (auto f : *formats) {
    if (f.format == VK_FORMAT_B8G8R8A8_UINT) {
      _format = f;
      break;
    }
  };
  formatFunc = format_func_get;
  return _format;
}
VkSurfaceFormatKHR
Swapchain::format_func_get(VSetup::SwapchainCapabilities *capabilities) {
  return _format;
}