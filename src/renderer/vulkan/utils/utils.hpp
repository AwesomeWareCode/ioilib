#ifndef __VULKAN_UTILS_HPP
#define __VULKAN_UTILS_HPP

#include <memory>
#include <span>
#include <vector>
#include <vulkan/vulkan_core.h>

class DescLayoutBuilder {
  std::vector<VkDescriptorSetLayoutBinding> bindings;

public:
  DescLayoutBuilder();

  /// Add a layout binding to the builder.
  DescLayoutBuilder &bind(uint32_t binding, VkDescriptorType type);

  /// Build the layout from all the layout bindings.
  VkDescriptorSetLayout build(VkDevice device, VkShaderStageFlags shaderStages,
                              void *pNext = nullptr,
                              VkDescriptorSetLayoutCreateFlags flags = 0);
  friend class VulkanRenderer;
};

class DescAllocator {
public:
  struct PoolSizeRatio {
    VkDescriptorType type;
    float ratio;
  };

  VkDescriptorPool pool;

  void init_pool(VkDevice device, uint32_t maxSets,
                 std::span<PoolSizeRatio> poolRatios);
  void clear_descriptors(VkDevice device);
  void destroy_pool(VkDevice device);

  VkDescriptorSet allocate(VkDevice device, VkDescriptorSetLayout layout);
};

#endif