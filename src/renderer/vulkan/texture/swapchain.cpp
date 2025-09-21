#include "../setup/vsetup.hpp"
#include "ioilib/utils/print.hpp"
#include "texture.hpp"
#include <cstddef>
#include <cstdint>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

Swapchain *Swapchain::create(VulkanRenderer *renderer) {
  Swapchain *th = new Swapchain(renderer);

  th->setup();

  return th;
}

Swapchain::~Swapchain() { this->destroy(); }

void Swapchain::setup() {
  auto renderer = this->mRenderer;
  auto window = renderer->window();
  auto width = window->width();
  auto height = window->height();
  auto setup = renderer->setup();

  auto device = setup->physical_device();
  auto families = setup->get_queue_families(window, device);
  auto support = setup->get_swapchain_capabilites(device, window, families);
  if (!support.valid()) {
    panic("Unknown swapchain capabilities, this device should not be rendered "
          "to but is set to be rendered to anyways?");
  }
  auto formats = support.formats();
  if (formats->size() < 0) {
    panic("GPU does not support any swapchain formats");
  }
  auto capabilities = support.capabilities();

  mSwapExtent = VkExtent2D({
      .width = (uint32_t)width,
      .height = (uint32_t)height,
  });

  mTempImages = (VkImage *)malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkImage));
  // Go through the available formats and select the one that's SRGB.
  mFormat = formats->at(0);
  bool formatSet = false;
  bool knownNVProblem = false;
  for (auto f : *formats) {
    if (f.format == VK_FORMAT_B8G8R8A8_UNORM &&
        f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
      knownNVProblem = true;
    }
    if (f.format == VK_FORMAT_B8G8R8A8_SRGB &&
        f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
      mFormat = f;
      formatSet = true;
      break;
    }
  };
  if (!formatSet) {
    std::string errMsg = "";
    if (knownNVProblem) {
      errMsg += "\n\n!! The below message is a issue reproducable by using old "
                "NVIDIA "
                "drivers. Please upgrade your drivers !! \n\n";
    }
    errMsg += "No avaliable swapchain format with VK_FORMAT_B8G8R8A8_SRGB "
              "and VK_COLOR_SPACE_SRGB_NONLINEAR_KHR. ";
    panic("{}", errMsg.c_str());
  }

  // handle vsync.
  mMode = VK_PRESENT_MODE_FIFO_KHR;
  if (!window->flags().vsyncHint) {
    // We want the present mode to be Mailbox KHR. But we might have to use FIFO
    // KHR because *checks notes* oh it's NVIDIA's Linux drivers. Ok. Thanks
    // NVIDIA. Fuck you too.
    mMode = VK_PRESENT_MODE_FIFO_KHR;
    for (auto mode : *support.present_modes()) {
      if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
        mMode = mode;
        break;
      }
    };
  }

  VkSwapchainCreateInfoKHR createInfo{
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = window->vk_surface(),
      .minImageCount = capabilities->minImageCount,
      .imageFormat = mFormat.format,
      .imageColorSpace = mFormat.colorSpace,
      .imageExtent = mSwapExtent,
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                    VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                    VK_IMAGE_USAGE_SAMPLED_BIT,
      // th is how we specify no transformation.
      .preTransform = capabilities->currentTransform,
      .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = mMode,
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

  mCreateInfo = createInfo;

  this->create();
}

void Swapchain::create() {
  auto setup = mRenderer->setup();
  auto window = mRenderer->window();
  auto logical_device = setup->logical_device();

  mSwapExtent = VkExtent2D({
      .width = (uint32_t)window->width(),
      .height = (uint32_t)window->height() - 1,
  });
  mCreateInfo.imageExtent = mSwapExtent;

  VkResult result;
  VK_CMD(
      vkCreateSwapchainKHR(logical_device, &mCreateInfo, nullptr, &mSwapchain));

  uint32_t imageCount;
  VK_CMD(
      vkGetSwapchainImagesKHR(logical_device, mSwapchain, &imageCount, NULL));

  VK_CMD(vkGetSwapchainImagesKHR(logical_device, mSwapchain, &imageCount,
                                 mTempImages));

  for (int i = 0; i < imageCount; i++) {
    mImages[i] = new VulkanTexture(
        mRenderer, mTempImages[i],
        Vec2(mSwapExtent.width - 1, mSwapExtent.height - 1), mFormat.format);
    mImages[i]->mDoDestroy = false;

    if (i >= MAX_FRAMES_IN_FLIGHT) {
      break;
    }
  }
}

void Swapchain::destroy() {
  auto logical_device = mRenderer->setup()->logical_device();

  vkDestroySwapchainKHR(logical_device, mSwapchain, nullptr);

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (mImages[i] != nullptr) {
      delete mImages[i];
    }
  }
}

void Swapchain::recreate() {
  this->destroy();
  this->create();
}
