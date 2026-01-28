#include "command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <vulkan/vulkan_core.h>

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
  assert(this->mPool != nullptr);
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
  assert(this->mPool != nullptr);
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
  VkImageMemoryBarrier barrier{
      .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
      .pNext = nullptr,
      .srcAccessMask = 0,
      .dstAccessMask = 0,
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

  vkCmdPipelineBarrier(mBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT,
                       VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                       nullptr, 1, &barrier);
}

void CommandPool::transition_image_vtex(VulkanTexture *tex,
                                        VkImageLayout newLayout) {
  if (newLayout != tex->old_layout()) [[unlikely]] {
    this->transition_image(tex->image(), tex->old_layout(), newLayout);
    tex->register_cur_layout(newLayout);
  }
};
void CommandPool::transition_image_swapchain(SwapchainImage *tex,
                                             VkImageLayout newLayout) {
  if (newLayout != tex->old_layout()) [[unlikely]] {
    this->transition_image(tex->image, tex->old_layout(), newLayout);
    tex->register_cur_layout(newLayout);
  }
};

void CommandPool::untransition_image_vtex(VulkanTexture *tex) {
  if (tex->cur_layout() != tex->old_layout()) [[unlikely]] {
    transition_image_vtex(tex, tex->old_layout());
    tex->unregister_cur_layout();
  }
}

void CommandPool::untransition_image_swapchain(SwapchainImage *tex) {
  if (tex->cur_layout() != tex->old_layout()) [[unlikely]] {
    transition_image_swapchain(tex, tex->old_layout());
    tex->unregister_cur_layout();
  }
}
void CommandPool::begin_query(VkQueryPool queryPool, uint32_t query,
                              VkQueryControlFlags flags) {
  vkCmdBeginQuery(mBuffer, queryPool, query, flags);
}
void CommandPool::begin_render_pass(
    const VkRenderPassBeginInfo *pRenderPassBegin, VkSubpassContents contents) {
  vkCmdBeginRenderPass(mBuffer, pRenderPassBegin, contents);
}
void CommandPool::begin_render_pass2(
    const VkRenderPassBeginInfo *pRenderPassBegin,
    const VkSubpassBeginInfo *pSubpassBeginInfo) {
  vkCmdBeginRenderPass2(mBuffer, pRenderPassBegin, pSubpassBeginInfo);
}
void CommandPool::bind_descriptor_sets(VkPipelineBindPoint pipelineBindPoint,
                                       VkPipelineLayout layout,
                                       uint32_t firstSet,
                                       uint32_t descriptorSetCount,
                                       const VkDescriptorSet *pDescriptorSets,
                                       uint32_t dynamicOffsetCount,
                                       const uint32_t *pDynamicOffsets) {
  vkCmdBindDescriptorSets(mBuffer, pipelineBindPoint, layout, firstSet,
                          descriptorSetCount, pDescriptorSets,
                          dynamicOffsetCount, pDynamicOffsets);
}
void CommandPool::bind_index_buffer(VkBuffer buffer, VkDeviceSize offset,
                                    VkIndexType indexType) {
  vkCmdBindIndexBuffer(mBuffer, buffer, offset, indexType);
}
void CommandPool::bind_pipeline(VkPipelineBindPoint pipelineBindPoint,
                                VkPipeline pipeline) {
  vkCmdBindPipeline(mBuffer, pipelineBindPoint, pipeline);
}

void CommandPool::bind_vertex_buffers(uint32_t firstBinding,
                                      uint32_t bindingCount,
                                      const VkBuffer *pBuffers,
                                      const VkDeviceSize *pOffsets) {
  vkCmdBindVertexBuffers(mBuffer, firstBinding, bindingCount, pBuffers,
                         pOffsets);
}
void CommandPool::blit_image(VkImage srcImage, VkImageLayout srcImageLayout,
                             VkImage dstImage, VkImageLayout dstImageLayout,
                             uint32_t regionCount, const VkImageBlit *pRegions,
                             VkFilter filter) {
  vkCmdBlitImage(mBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout,
                 regionCount, pRegions, filter);
}
void CommandPool::clear_attachments(uint32_t attachmentCount,
                                    const VkClearAttachment *pAttachments,
                                    uint32_t rectCount,
                                    const VkClearRect *pRects) {
  vkCmdClearAttachments(mBuffer, attachmentCount, pAttachments, rectCount,
                        pRects);
}
void CommandPool::clear_color_image(VkImage image, VkImageLayout imageLayout,
                                    const VkClearColorValue *pColor,
                                    uint32_t rangeCount,
                                    const VkImageSubresourceRange *pRanges) {
  vkCmdClearColorImage(mBuffer, image, imageLayout, pColor, rangeCount,
                       pRanges);
}
void CommandPool::clear_depth_stencil_image(
    VkImage image, VkImageLayout imageLayout,
    const VkClearDepthStencilValue *pDepthStencil, uint32_t rangeCount,
    const VkImageSubresourceRange *pRanges) {
  vkCmdClearDepthStencilImage(mBuffer, image, imageLayout, pDepthStencil,
                              rangeCount, pRanges);
}
void CommandPool::copy_buffer(VkBuffer srcBuffer, VkBuffer dstBuffer,
                              uint32_t regionCount,
                              const VkBufferCopy *pRegions) {
  vkCmdCopyBuffer(mBuffer, srcBuffer, dstBuffer, regionCount, pRegions);
}
void CommandPool::copy_buffer_to_image(VkBuffer srcBuffer, VkImage dstImage,
                                       VkImageLayout dstImageLayout,
                                       uint32_t regionCount,
                                       const VkBufferImageCopy *pRegions) {
  vkCmdCopyBufferToImage(mBuffer, srcBuffer, dstImage, dstImageLayout,
                         regionCount, pRegions);
}
void CommandPool::copy_image(VkImage srcImage, VkImageLayout srcImageLayout,
                             VkImage dstImage, VkImageLayout dstImageLayout,
                             uint32_t regionCount,
                             const VkImageCopy *pRegions) {
  vkCmdCopyImage(mBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout,
                 regionCount, pRegions);
}
void CommandPool::copy_image_to_buffer(VkImage srcImage,
                                       VkImageLayout srcImageLayout,
                                       VkBuffer dstBuffer, uint32_t regionCount,
                                       const VkBufferImageCopy *pRegions) {
  vkCmdCopyImageToBuffer(mBuffer, srcImage, srcImageLayout, dstBuffer,
                         regionCount, pRegions);
}
void CommandPool::copy_query_pool_results(
    VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount,
    VkBuffer dstBuffer, VkDeviceSize dstOffset, VkDeviceSize stride,
    VkQueryResultFlags flags) {
  vkCmdCopyQueryPoolResults(mBuffer, queryPool, firstQuery, queryCount,
                            dstBuffer, dstOffset, stride, flags);
}
void CommandPool::dispatch(uint32_t groupCountX, uint32_t groupCountY,
                           uint32_t groupCountZ) {
  vkCmdDispatch(mBuffer, groupCountX, groupCountY, groupCountZ);
}
void CommandPool::dispatch_base(uint32_t baseGroupX, uint32_t baseGroupY,
                                uint32_t baseGroupZ, uint32_t groupCountX,
                                uint32_t groupCountY, uint32_t groupCountZ) {
  vkCmdDispatchBase(mBuffer, baseGroupX, baseGroupY, baseGroupZ, groupCountX,
                    groupCountY, groupCountZ);
}
void CommandPool::dispatch_indirect(VkBuffer buffer, VkDeviceSize offset) {
  vkCmdDispatchIndirect(mBuffer, buffer, offset);
}
void CommandPool::draw(uint32_t vertexCount, uint32_t instanceCount,
                       uint32_t firstVertex, uint32_t firstInstance) {
  vkCmdDraw(mBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}
void CommandPool::draw_indexed(uint32_t indexCount, uint32_t instanceCount,
                               uint32_t firstIndex, int32_t vertexOffset,
                               uint32_t firstInstance) {
  vkCmdDrawIndexed(mBuffer, indexCount, instanceCount, firstIndex, vertexOffset,
                   firstInstance);
}
void CommandPool::draw_indexed_indirect(VkBuffer buffer, VkDeviceSize offset,
                                        uint32_t drawCount, uint32_t stride) {
  vkCmdDrawIndexedIndirect(mBuffer, buffer, offset, drawCount, stride);
}
void CommandPool::draw_indexed_indirect_count(
    VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer,
    VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
  vkCmdDrawIndexedIndirectCount(mBuffer, buffer, offset, countBuffer,
                                countBufferOffset, maxDrawCount, stride);
}
void CommandPool::draw_indirect(VkBuffer buffer, VkDeviceSize offset,
                                uint32_t drawCount, uint32_t stride) {
  vkCmdDrawIndirect(mBuffer, buffer, offset, drawCount, stride);
}
void CommandPool::draw_indirect_count(VkBuffer buffer, VkDeviceSize offset,
                                      VkBuffer countBuffer,
                                      VkDeviceSize countBufferOffset,
                                      uint32_t maxDrawCount, uint32_t stride) {
  vkCmdDrawIndirectCount(mBuffer, buffer, offset, countBuffer,
                         countBufferOffset, maxDrawCount, stride);
}
void CommandPool::end_query(VkQueryPool queryPool, uint32_t query) {
  vkCmdEndQuery(mBuffer, queryPool, query);
}
void CommandPool::end_render_pass() { vkCmdEndRenderPass(mBuffer); }
void CommandPool::end_render_pass2(const VkSubpassEndInfo *pSubpassEndInfo) {
  vkCmdEndRenderPass2(mBuffer, pSubpassEndInfo);
}
void CommandPool::execute_commands(uint32_t commandBufferCount,
                                   const VkCommandBuffer *pCommandBuffers) {
  vkCmdExecuteCommands(mBuffer, commandBufferCount, pCommandBuffers);
}
void CommandPool::fill_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                              VkDeviceSize size, uint32_t data) {
  vkCmdFillBuffer(mBuffer, dstBuffer, dstOffset, size, data);
}
void CommandPool::next_subpass(VkSubpassContents contents) {
  vkCmdNextSubpass(mBuffer, contents);
}
void CommandPool::next_subpass2(const VkSubpassBeginInfo *pSubpassBeginInfo,
                                const VkSubpassEndInfo *pSubpassEndInfo) {
  vkCmdNextSubpass2(mBuffer, pSubpassBeginInfo, pSubpassEndInfo);
}
void CommandPool::pipeline_barrier(
    VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask,
    VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount,
    const VkMemoryBarrier *pMemoryBarriers, uint32_t bufferMemoryBarrierCount,
    const VkBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t imageMemoryBarrierCount,
    const VkImageMemoryBarrier *pImageMemoryBarriers) {
  vkCmdPipelineBarrier(mBuffer, srcStageMask, dstStageMask, dependencyFlags,
                       memoryBarrierCount, pMemoryBarriers,
                       bufferMemoryBarrierCount, pBufferMemoryBarriers,
                       imageMemoryBarrierCount, pImageMemoryBarriers);
}
void CommandPool::push_constants(VkPipelineLayout layout,
                                 VkShaderStageFlags stageFlags, uint32_t offset,
                                 uint32_t size, const void *pValues) {
  vkCmdPushConstants(mBuffer, layout, stageFlags, offset, size, pValues);
}

void CommandPool::reset_event(VkEvent event, VkPipelineStageFlags stageMask) {
  vkCmdResetEvent(mBuffer, event, stageMask);
}
void CommandPool::reset_query_pool(VkQueryPool queryPool, uint32_t firstQuery,
                                   uint32_t queryCount) {
  vkCmdResetQueryPool(mBuffer, queryPool, firstQuery, queryCount);
}
void CommandPool::resolve_image(VkImage srcImage, VkImageLayout srcImageLayout,
                                VkImage dstImage, VkImageLayout dstImageLayout,
                                uint32_t regionCount,
                                const VkImageResolve *pRegions) {
  vkCmdResolveImage(mBuffer, srcImage, srcImageLayout, dstImage, dstImageLayout,
                    regionCount, pRegions);
}
void CommandPool::set_blend_constants(const float *blendConstants) {
  vkCmdSetBlendConstants(mBuffer, blendConstants);
}
void CommandPool::set_depth_bias(float depthBiasConstantFactor,
                                 float depthBiasClamp,
                                 float depthBiasSlopeFactor) {
  vkCmdSetDepthBias(mBuffer, depthBiasConstantFactor, depthBiasClamp,
                    depthBiasSlopeFactor);
}
void CommandPool::set_depth_bounds(float minDepthBounds, float maxDepthBounds) {
  vkCmdSetDepthBounds(mBuffer, minDepthBounds, maxDepthBounds);
}
void CommandPool::set_device_mask(uint32_t deviceMask) {
  vkCmdSetDeviceMask(mBuffer, deviceMask);
}
void CommandPool::set_event(VkEvent event, VkPipelineStageFlags stageMask) {
  vkCmdSetEvent(mBuffer, event, stageMask);
}
void CommandPool::set_line_width(float lineWidth) {
  vkCmdSetLineWidth(mBuffer, lineWidth);
}
void CommandPool::set_scissor(uint32_t firstScissor, uint32_t scissorCount,
                              const VkRect2D *pScissors) {
  vkCmdSetScissor(mBuffer, firstScissor, scissorCount, pScissors);
}
void CommandPool::set_stencil_compare_mask(VkStencilFaceFlags faceMask,
                                           uint32_t compareMask) {
  vkCmdSetStencilCompareMask(mBuffer, faceMask, compareMask);
}
void CommandPool::set_stencil_reference(VkStencilFaceFlags faceMask,
                                        uint32_t reference) {
  vkCmdSetStencilReference(mBuffer, faceMask, reference);
}
void CommandPool::set_stencil_write_mask(VkStencilFaceFlags faceMask,
                                         uint32_t writeMask) {
  vkCmdSetStencilWriteMask(mBuffer, faceMask, writeMask);
}
void CommandPool::set_viewport(uint32_t firstViewport, uint32_t viewportCount,
                               const VkViewport *pViewports) {
  vkCmdSetViewport(mBuffer, firstViewport, viewportCount, pViewports);
}
void CommandPool::update_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                                VkDeviceSize dataSize, const void *pData) {
  vkCmdUpdateBuffer(mBuffer, dstBuffer, dstOffset, dataSize, pData);
}
void CommandPool::wait_events(
    uint32_t eventCount, const VkEvent *pEvents,
    VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask,
    uint32_t memoryBarrierCount, const VkMemoryBarrier *pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const VkBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t imageMemoryBarrierCount,
    const VkImageMemoryBarrier *pImageMemoryBarriers) {
  vkCmdWaitEvents(mBuffer, eventCount, pEvents, srcStageMask, dstStageMask,
                  memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount,
                  pBufferMemoryBarriers, imageMemoryBarrierCount,
                  pImageMemoryBarriers);
}
void CommandPool::write_timestamp(VkPipelineStageFlagBits pipelineStage,
                                  VkQueryPool queryPool, uint32_t query) {
  vkCmdWriteTimestamp(mBuffer, pipelineStage, queryPool, query);
}
