#include "command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "../vulkan_functions.h"
#include <cassert>
#include <cstdint>
#include <ioilib/utils/panic.hpp>

CommandPool *CommandPool::create(VulkanRenderer *r) {
  CommandPool *th = new CommandPool();

  th->set_renderer(r);

  auto setup = th->renderer()->setup();

  auto device = setup->physical_device();
  auto logicalDevice = setup->logical_device();

  auto families = setup->get_queue_families(r->window(), device);

  uint32_t family;
  if (families.graphicsFamily.has_value()) {
    family = families.graphicsFamily.value();
  } else {
    family = families.presentFamily.value();
  }
  VkCommandPoolCreateInfo poolInfo = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
      .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
      .queueFamilyIndex = family,
  };

  VK_CMD(vkCreateCommandPool(logicalDevice, &poolInfo, nullptr, &th->mPool));

  th->alloc_buffers(VK_COMMAND_BUFFER_LEVEL_PRIMARY, &th->mBuffer, 1);

  return th;
}

void CommandPool::alloc_buffers(VkCommandBufferLevel level,
                                VkCommandBuffer *buffers, uint32_t num) {
  assert(this->mPool);
  auto logicalDevice = this->renderer()->setup()->logical_device();

  VkCommandBufferAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
      .commandPool = this->mPool,
      .level = level,
      .commandBufferCount = num,
  };
  VK_CMD(vkAllocateCommandBuffers(logicalDevice, &allocInfo, buffers));
}

void CommandPool::free_buffers(VkCommandBuffer *buffers, uint32_t num) {
  assert(this->mPool);
  auto device = this->renderer()->setup()->logical_device();

  vkFreeCommandBuffers(device, this->mPool, num, buffers);
}

CommandPool::~CommandPool() {

  auto setup = this->renderer()->setup();

  auto device = setup->logical_device();

  vkFreeCommandBuffers(device, mPool, 1, &mBuffer);

  vkDestroyCommandPool(device, mPool, nullptr);
}

void CommandPool::begin_command_buffer(VkCommandBufferBeginInfo *beginInfo,
                                       uint32_t imageIndex) {
  VK_CMD(vkBeginCommandBuffer(mBuffer, beginInfo));
}

void CommandPool::end_command_buffer() { VK_CMD(vkEndCommandBuffer(mBuffer)); };

void CommandPool::reset_command_buffer() {
  VK_CMD(vkResetCommandBuffer(mBuffer, 0));
}

void CommandPool::transition_image(VkImage img, VkImageLayout oldLayout,
                                   VkImageLayout newLayout) {
  if (newLayout == VK_IMAGE_LAYOUT_UNDEFINED) {
    panic("new layout is undefined");
  }
  VkImageMemoryBarrier barrier{
      .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
      .pNext = nullptr,
      // full memory dependency: every transition is also used as the barrier
      // between e.g. rendering to a texture and then blitting/sampling it.
      .srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT,
      .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT,
      .oldLayout = oldLayout,
      .newLayout = newLayout,
      .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
      .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
      .image = img,
      .subresourceRange =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
  };

  vkCmdPipelineBarrier(mBuffer, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
                       VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0,
                       nullptr, 1, &barrier);
}

void CommandPool::transition_image_vtex(VulkanTexture *tex,
                                        VkImageLayout newLayout) {
  this->transition_image(tex->image(), tex->cur_layout(), newLayout);
  tex->register_cur_layout(newLayout);
};
void CommandPool::transition_image_swapchain(SwapchainImage *tex,
                                             VkImageLayout newLayout) {
  this->transition_image(tex->image, tex->cur_layout(), newLayout);
  tex->register_cur_layout(newLayout);
};

void CommandPool::untransition_image_vtex(VulkanTexture *tex) {
  if (tex->old_layout() != VK_IMAGE_LAYOUT_UNDEFINED) {
    this->transition_image(tex->image(), tex->cur_layout(), tex->old_layout());
    tex->register_cur_layout(tex->old_layout());
  }
}

void CommandPool::untransition_image_swapchain(SwapchainImage *tex) {
  if (tex->old_layout() != VK_IMAGE_LAYOUT_UNDEFINED) {
    this->transition_image(tex->image, tex->cur_layout(), tex->old_layout());
    tex->register_cur_layout(tex->old_layout());
  }
}
