#pragma once

#include "../setup/vsetup.hpp"
#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

extern "C" {
struct rs_CommandPool *rs_CommandPool_create(vkInstanceHolder,
                                             struct rs_VSetup *, VkSurfaceKHR);
void rs_CommandPool_drop(struct rs_CommandPool *, struct rs_VSetup *);
void rs_CommandPool_push_framebuffer(struct rs_CommandPool *, VkFramebuffer fb);
void rs_CommandPool_clear_framebuffers(struct rs_CommandPool *,
                                       struct rs_VSetup *);
VkCommandBuffer rs_CommandPool_buffer(struct rs_CommandPool *);
void rs_CommandPool_transition_image(struct rs_CommandPool *,
                                     struct rs_VSetup *, VkImage img,
                                     VkImageLayout oldLayout,
                                     VkImageLayout newLayout);
}

class CommandPool : public HasVulkanRenderer {
  struct rs_CommandPool *mRS;

public:
  static CommandPool *create(VulkanRenderer *r) {
    CommandPool *th = new CommandPool();

    th->set_renderer(r);

    th->mRS = rs_CommandPool_create(r->window()->vk_instance_holder(),
                                    r->setup()->mRS, r->window()->vk_surface());

    return th;
  };
  ~CommandPool() { rs_CommandPool_drop(this->mRS, renderer()->setup()->mRS); };

  VkCommandBuffer buffer() { return rs_CommandPool_buffer(this->mRS); };
  void push_framebuffer(VkFramebuffer fb) {
    rs_CommandPool_push_framebuffer(this->mRS, fb);
  }
  void clear_framebuffers() {
    rs_CommandPool_clear_framebuffers(this->mRS, renderer()->setup()->mRS);
  }

  void transition_image(VkImage img, VkImageLayout oldLayout,
                        VkImageLayout newLayout) {
    rs_CommandPool_transition_image(mRS, renderer()->setup()->mRS, img,
                                    oldLayout, newLayout);
  };

  void transition_image_vtex(VulkanTexture *tex, VkImageLayout newLayout) {
    this->transition_image(tex->image(), tex->old_layout(), newLayout);
    tex->register_cur_layout(newLayout);
  };
  void transition_image_swapchain(SwapchainImage *tex,
                                  VkImageLayout newLayout) {

    this->transition_image(tex->image, tex->old_layout(), newLayout);
    tex->register_cur_layout(newLayout);
  };

  void untransition_image_vtex(VulkanTexture *tex) {
    transition_image_vtex(tex, tex->old_layout());
    tex->unregister_cur_layout();
  }

  void untransition_image_swapchain(SwapchainImage *tex) {
    transition_image_swapchain(tex, tex->old_layout());
    tex->unregister_cur_layout();
  }
};
