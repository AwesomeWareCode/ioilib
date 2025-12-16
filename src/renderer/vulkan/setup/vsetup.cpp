#include "vsetup.hpp"
#include "../../../utils/ioilib_rust.h"
#include <cstdlib>
#include <vulkan/vulkan_core.h>

extern "C" {
struct rs_VSetup *rs_vsetup_new(vkInstanceHolder, VkSurfaceKHR, size_t idx);
VkQueue rs_vsetup_graphics_queue(struct rs_VSetup *);
VkQueue rs_vsetup_present_queue(struct rs_VSetup *);
VkDevice rs_vsetup_logical_device(struct rs_VSetup *);
}

#define rs_vsetup_free(x) ioilib_rust_type_free(x)

VSetup *VSetup::create(VulkanRenderer *renderer, size_t idx) {
  VSetup *th = new VSetup();

  th->set_renderer(renderer);

  // th->choose_physical_device(idx);
  // th->setup_logical_device();

  auto win = renderer->window();
  auto inst = win->vk_instance_holder();
  auto surface = win->vk_surface();
  th->mRS = rs_vsetup_new(inst, surface, idx);

  return th;
}

VSetup::~VSetup() { rs_vsetup_free(this->mRS); }

VkQueue VSetup::graphics_queue() { return rs_vsetup_graphics_queue(mRS); };
VkQueue VSetup::present_queue() { return rs_vsetup_present_queue(mRS); };
VkDevice VSetup::logical_device() { return rs_vsetup_logical_device(mRS); };
