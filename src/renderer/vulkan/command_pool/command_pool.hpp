#pragma once

#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

class CommandPool : public HasVulkanRenderer {
  VkCommandPool mPool;
  VkCommandBuffer mBuffer;
  size_t mIndex;

protected:
  CommandPool() {};
  void transition_image(VkImage img, VkImageLayout oldLayout,
                        VkImageLayout newLayout);

public:
  std::list<VkFramebuffer> framebuffers;

  static CommandPool *create(VulkanRenderer *r);
  void alloc_buffers(VkCommandBufferLevel level, VkCommandBuffer *buffers,
                     uint32_t num);
  void free_buffers(VkCommandBuffer *buffers, uint32_t num);
  ~CommandPool();

  VkCommandBuffer buffer() { return mBuffer; }
  void transition_image_vtex(VulkanTexture *tex, VkImageLayout newLayout);
  void transition_image_swapchain(SwapchainImage *tex, VkImageLayout newLayout);

  void untransition_image_vtex(VulkanTexture *tex);
  void untransition_image_swapchain(SwapchainImage *tex);
};
