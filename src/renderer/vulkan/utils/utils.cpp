#include "utils.hpp"
#include <cstdint>
#include <span>
#include <vector>
#include <vulkan/vulkan_core.h>

DescLayoutBuilder::DescLayoutBuilder() {}
DescLayoutBuilder &DescLayoutBuilder::bind(uint32_t binding,
                                           VkDescriptorType type) {
  bindings.push_back((VkDescriptorSetLayoutBinding){
      .binding = binding,
      .descriptorType = type,
      .descriptorCount = 1,
  });
  return *this;
}

VkDescriptorSetLayout
DescLayoutBuilder::build(VkDevice device, VkShaderStageFlags shaderStages,
                         void *pNext, VkDescriptorSetLayoutCreateFlags flags) {
  for (auto &b : bindings) {
    b.stageFlags |= shaderStages;
  }

  VkDescriptorSetLayoutCreateInfo info = (VkDescriptorSetLayoutCreateInfo){
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .pNext = pNext,
      .flags = flags,
      .bindingCount = (uint32_t)bindings.size(),
      .pBindings = bindings.data(),
  };
  VkDescriptorSetLayout set;
  vkCreateDescriptorSetLayout(device, &info, nullptr, &set);

  return set;
}

void DescAllocator::init_pool(
    VkDevice device, uint32_t maxSets,
    std::span<DescAllocator::PoolSizeRatio> poolRatios) {

  std::vector<VkDescriptorPoolSize> poolSizes;
  for (PoolSizeRatio ratio : poolRatios) {
    poolSizes.push_back(VkDescriptorPoolSize{
        .type = ratio.type,
        .descriptorCount = uint32_t(ratio.ratio * maxSets)});
  }

  VkDescriptorPoolCreateInfo pool_info = (VkDescriptorPoolCreateInfo){
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .flags = 0,
      .maxSets = maxSets,
      .poolSizeCount = (uint32_t)poolSizes.size(),
      .pPoolSizes = poolSizes.data(),
  };

  vkCreateDescriptorPool(device, &pool_info, nullptr, &pool);
}

void DescAllocator::clear_descriptors(VkDevice device) {
  vkResetDescriptorPool(device, pool, 0);
}

void DescAllocator::destroy_pool(VkDevice device) {
  vkDestroyDescriptorPool(device, pool, nullptr);
}

VkDescriptorSet DescAllocator::allocate(VkDevice device,
                                        VkDescriptorSetLayout layout) {
  VkDescriptorSetAllocateInfo allocInfo = {
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .pNext = nullptr,
      .descriptorPool = pool,
      .descriptorSetCount = 1,
      .pSetLayouts = &layout,
  };

  VkDescriptorSet ds;
  vkAllocateDescriptorSets(device, &allocInfo, &ds);

  return ds;
}