#include "../../command_pool/command_pool.hpp"
#include "../../setup/vsetup.hpp"
#include "../../vulkan.hpp"
#include <ioilib/utils/panic.hpp>

#include "../../vulkan_functions.h"

void VulkanRenderer::screenshot_command_execute(VRC cmd) {
  SwapchainImage *srcImage = this->mCurrentSwapchainImage;
  auto window = this->window();
  auto device = this->setup()->logical_device();
  auto command_pool = this->command_pool();

  auto width = (uint32_t)window->width();
  auto height = (uint32_t)window->height();

  VkImage dstImage;
  VkImageCreateInfo imageCreateCI{
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = VK_FORMAT_R8G8B8A8_UNORM,
      .extent =
          {
              .width = width,
              .height = height,
              .depth = 1,
          },
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .tiling = VK_IMAGE_TILING_LINEAR,
      .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  };
  VK_CMD(vkCreateImage(device, &imageCreateCI, nullptr, &dstImage));

  VkMemoryRequirements memRequirements;
  VkMemoryAllocateInfo memAllocInfo = {
      .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
  };
  VkDeviceMemory dstImageMemory;
  vkGetImageMemoryRequirements(device, dstImage, &memRequirements);
  memAllocInfo.allocationSize = memRequirements.size;
  // Memory must be host visible to copy from
  memAllocInfo.memoryTypeIndex = this->find_mem_type(
      memRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
  VK_CMD(vkAllocateMemory(device, &memAllocInfo, nullptr, &dstImageMemory));
  VK_CMD(vkBindImageMemory(device, dstImage, dstImageMemory, 0));

  command_pool->transition_image(dstImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  command_pool->transition_image_swapchain(
      srcImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  VkImageCopy imageCopyRegion{
      .srcSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .layerCount = 1,
          },
      .dstSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .layerCount = 1,
          },
      .extent{
          .width = width,
          .height = height,
          .depth = 1,
      },
  };

  vkCmdCopyImage(command_pool->buffer(), srcImage->image,
                 srcImage->cur_layout(), dstImage,
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &imageCopyRegion);

  command_pool->transition_image(dstImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                 VK_IMAGE_LAYOUT_GENERAL);
  command_pool->untransition_image_swapchain(srcImage);

  VkImageSubresource subResource{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0};
  VkSubresourceLayout subResourceLayout;
  vkGetImageSubresourceLayout(device, dstImage, &subResource,
                              &subResourceLayout);

  const char *data;
  vkMapMemory(device, dstImageMemory, 0, VK_WHOLE_SIZE, 0, (void **)&data);
  data += subResourceLayout.offset;

  auto img = Image::from_raw(
      width, height, std::vector<uint8_t>(data, data + (width * height * 4)));

  printf("what\n");
  cmd.variant.d.function(&img);
}
