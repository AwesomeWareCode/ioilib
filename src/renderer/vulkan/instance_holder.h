#ifndef __VK_INSTANCE_HOLDER_H
#define __VK_INSTANCE_HOLDER_H

#include <vulkan/vulkan.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct rs_vkInstanceHolder *vkInstanceHolder;
vkInstanceHolder new_instance_holder(VkAllocationCallbacks *, bool);
void instance_holder_free(vkInstanceHolder);
VkInstance instance_holder_get_instance(vkInstanceHolder);

#ifdef __cplusplus
}
#endif

#endif
