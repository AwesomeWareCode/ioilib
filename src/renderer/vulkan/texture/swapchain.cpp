#include "../setup/vsetup.hpp"
#include "../vulkan_functions.h"
#include "ioilib/utils/panic.hpp"
#include "ioilib/utils/print.hpp"
#include "texture.hpp"
#include <cstddef>
#include <cstdint>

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
  bool atLeastWeHaveFifoRelaxed = false;
  if (!window->flags().vsyncHint) {
    // we want the present mode to be mailbox KHR, but we might have to fall
    // back to others because some drivers don't have it.
    struct {
      bool mailbox = false;
      bool immediate = false;
      bool fifo = false;
      bool fifo_relaxed = false;
    } has;
    for (auto mode : *support.present_modes()) {
      if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
        has.mailbox = true;
      }
      if (mode == VK_PRESENT_MODE_IMMEDIATE_KHR) {
        has.immediate = true;
      }
      if (mode == VK_PRESENT_MODE_FIFO_KHR) {
        has.fifo = true;
      }
      if (mode == VK_PRESENT_MODE_FIFO_RELAXED_KHR) {
        has.fifo_relaxed = true;
      }
    }
    if (has.mailbox) {
      println("using mailbox vsync");
      mMode = VK_PRESENT_MODE_MAILBOX_KHR;
    } else if (has.immediate) {
      println("using immediate vsync");
      mMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
    } else if (has.fifo_relaxed) {
      println("using \"fifo relaxed\" vsync");
      mMode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
    } else if (has.fifo) {
      println("using \"fifo\" vsync");
      mMode = VK_PRESENT_MODE_FIFO_KHR;
    } else {
      println("Could not set vsync, no KHRs avaliable");
    }
  }
  if (mMode != VK_PRESENT_MODE_MAILBOX_KHR && atLeastWeHaveFifoRelaxed) {
    mMode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
  }

  // Transparent windows need a non-opaque composite alpha mode. Our blending
  // produces premultiplied output, so prefer that.
  VkCompositeAlphaFlagBitsKHR compositeAlpha =
      VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
  if (window->flags().windowTransparent) {
    auto supported = capabilities->supportedCompositeAlpha;
    if (supported & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) {
      compositeAlpha = VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR;
    } else if (supported & VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR) {
      compositeAlpha = VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR;
    } else if (supported & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) {
      compositeAlpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
    } else {
      println("Transparent window requested, but the surface only supports "
              "opaque composite alpha");
    }
  }

  this->mSwapchainCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .surface = window->vk_surface(),
      .minImageCount = capabilities->minImageCount,
      .imageFormat = mFormat.format,
      .imageColorSpace = mFormat.colorSpace,
      .imageExtent = mSwapExtent,
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                    VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                    VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                    VK_IMAGE_USAGE_SAMPLED_BIT,
      // th is how we specify no transformation.
      .preTransform = capabilities->currentTransform,
      .compositeAlpha = compositeAlpha,
      .presentMode = mMode,
      .clipped =
          true, // we don't care about the color of pixels that are obscured.
      .oldSwapchain = this->mSwapchain};

  this->mViewCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = this->mSwapchainCreateInfo.imageFormat,
      .components = {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G,
                     VK_COMPONENT_SWIZZLE_B, VK_COMPONENT_SWIZZLE_A},
      .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                           .baseMipLevel = 0,
                           .levelCount = VK_REMAINING_MIP_LEVELS,
                           .baseArrayLayer = 0,
                           .layerCount = VK_REMAINING_ARRAY_LAYERS}};

  if (families.graphicsFamily != -1) {
    // The graphics queue family can be the same, or different from, the
    // presentation queue. We wanna setup the swapchain appropriately.
    if (families.graphicsFamily != families.presentFamily) {
      this->mSwapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
      this->mSwapchainCreateInfo.queueFamilyIndexCount = 2;
      uint32_t indices[] = {(uint32_t)families.graphicsFamily.value(),
                            (uint32_t)families.presentFamily.value()};
      this->mSwapchainCreateInfo.pQueueFamilyIndices = indices;
    } else {
      this->mSwapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
      this->mSwapchainCreateInfo.queueFamilyIndexCount = 0;
      this->mSwapchainCreateInfo.pQueueFamilyIndices = nullptr;
    }
  } else if (families.presentFamily != -1) {
    this->mSwapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    this->mSwapchainCreateInfo.queueFamilyIndexCount = 1;
    this->mSwapchainCreateInfo.pQueueFamilyIndices =
        (uint32_t *)&families.presentFamily;
  } else {
    this->mSwapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    this->mSwapchainCreateInfo.queueFamilyIndexCount = 0;
    this->mSwapchainCreateInfo.pQueueFamilyIndices = nullptr;
  }

  this->create();
}

void Swapchain::create() { this->recreate(); }

SwapchainImage *Swapchain::acquire(VkSemaphore semaphore) {
  auto rsetup = this->mRenderer->setup();
  uint32_t idx;
  VkResult res =
      vkAcquireNextImageKHR(rsetup->logical_device(), this->mSwapchain,
                            UINT64_MAX, semaphore, VK_NULL_HANDLE, &idx);

  if (res == VK_ERROR_OUT_OF_DATE_KHR) {
    this->recreate();
    return this->acquire(semaphore);
  }

  this->mCurrImage.index = idx;
  this->mCurrImage.image = this->mImages[idx];
  this->mCurrImage.view = this->mViews[idx];
  return &this->mCurrImage;
}

void Swapchain::destroy() {
  auto logical_device = mRenderer->setup()->logical_device();

  vkDestroySwapchainKHR(logical_device, mSwapchain, nullptr);

  for (int i = 0; i < mImageCount; i++) {
    if (mViews[i]) {
      vkDestroyImageView(logical_device, mViews[i], nullptr);
    }
  }
}

void Swapchain::recreate() {
  auto setup = mRenderer->setup();
  auto window = mRenderer->window();
  auto logical_device = setup->logical_device();

  for (int i = 0; i < mImageCount; i++) {
    if (mViews[i] != VK_NULL_HANDLE) {
      vkDestroyImageView(logical_device, mViews[i], nullptr);
      mViews[i] = VK_NULL_HANDLE;
    }
  }

  VkSwapchainKHR oldSwapchain = this->mSwapchain;

  this->mSwapExtent = VkExtent2D{
      .width = (uint32_t)window->width(),
      .height = (uint32_t)window->height(),
  };

  this->mSwapchainCreateInfo.imageExtent = mSwapExtent;
  this->mSwapchainCreateInfo.oldSwapchain = oldSwapchain;

  VK_CMD(vkDeviceWaitIdle(logical_device));

  VK_CMD(vkCreateSwapchainKHR(logical_device, &mSwapchainCreateInfo, nullptr,
                              &mSwapchain));

  // passing it as oldSwapchain only retires it, it still owns its images (and
  // on wayland, their dmabuf/syncobj fds) until we destroy it.
  if (oldSwapchain != VK_NULL_HANDLE) {
    vkDestroySwapchainKHR(logical_device, oldSwapchain, nullptr);
  }

  vkGetSwapchainImagesKHR(logical_device, mSwapchain, &mImageCount, nullptr);
  if (mImageCount > MAX_SWAPCHAIN_IMAGES) {
    panic("driver gave us {} swapchain images, but MAX_SWAPCHAIN_IMAGES is {}",
          mImageCount, MAX_SWAPCHAIN_IMAGES);
  }
  VK_CMD(vkGetSwapchainImagesKHR(logical_device, mSwapchain, &mImageCount,
                                 &mImages[0]));
  for (int i = 0; i < this->mImageCount; i++) {
    this->mViewCreateInfo.image = this->mImages[i];
    VK_CMD(vkCreateImageView(logical_device, &this->mViewCreateInfo, nullptr,
                             &this->mViews[i]));
  }
}
