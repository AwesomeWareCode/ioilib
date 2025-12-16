#ifndef __VK_INSTANCE_HOLDER_H
#define __VK_INSTANCE_HOLDER_H

#include "../../utils/ioilib_rust.h"
#include <vulkan/vulkan.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct rs_vkInstanceHolder *vkInstanceHolder;
vkInstanceHolder new_instance_holder(VkAllocationCallbacks *, bool);
#define instance_holder_free(vkInstanceHolder)                                 \
  ioilib_rust_type_free(vkInstanceHolder);
VkInstance instance_holder_get_instance(vkInstanceHolder);

#ifdef __cplusplus
}
#endif

#endif
