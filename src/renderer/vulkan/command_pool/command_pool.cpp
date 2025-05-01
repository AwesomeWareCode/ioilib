#include "command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <memory>
#include <vulkan/vulkan_core.h>

CommandPool *CommandPool::create(std::shared_ptr<VulkanRenderer> r) {
  CommandPool *th = new CommandPool();

  th->set_renderer(r);

  auto setup = th->renderer()->setup();

  auto device = setup->physical_device();
  auto logicalDevice = setup->logical_device();

  auto families = setup->get_queue_families(device);

  VkCommandPoolCreateInfo poolInfo = {
      .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
      .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
      .queueFamilyIndex = families.graphicsFamily.value(),
  };

  if (vkCreateCommandPool(logicalDevice, &poolInfo, nullptr, &th->mPool)) {
    panic("failed to create command pool!");
  }

  VkCommandBufferAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
      .commandPool = th->mPool,
      .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
      .commandBufferCount = 1,
  };

  if (vkAllocateCommandBuffers(logicalDevice, &allocInfo, &th->mBuffer) !=
      VK_SUCCESS) {
    panic("failed to allocate command buffers!");
  }
  return th;
}

CommandPool::~CommandPool() {

  auto setup = this->renderer()->setup();

  auto device = setup->logical_device();

  vkDestroyCommandPool(device, mPool, nullptr);
}

void CommandPool::record(uint32_t imageIndex) {
  VkCommandBufferBeginInfo beginInfo{
      .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
  };

  if (vkBeginCommandBuffer(mBuffer, &beginInfo) != VK_SUCCESS) {
    panic("failed to begin recording command buffer!");
  }
}

void CommandPool::begin_conditional_rendering_ext(
    const VkConditionalRenderingBeginInfoEXT *pConditionalRenderingBegin) {
  vkCmdBeginConditionalRenderingEXT(mBuffer, pConditionalRenderingBegin);
}
void CommandPool::begin_debug_utils_label_ext(
    const VkDebugUtilsLabelEXT *pLabelInfo) {
  vkCmdBeginDebugUtilsLabelEXT(mBuffer, pLabelInfo);
}
void CommandPool::begin_query(VkQueryPool queryPool, uint32_t query,
                              VkQueryControlFlags flags) {
  vkCmdBeginQuery(mBuffer, queryPool, query, flags);
}
void CommandPool::begin_query_indexed_ext(VkQueryPool queryPool, uint32_t query,
                                          VkQueryControlFlags flags,
                                          uint32_t index) {
  vkCmdBeginQueryIndexedEXT(mBuffer, queryPool, query, flags, index);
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
void CommandPool::begin_transform_feedback_ext(
    uint32_t firstCounterBuffer, uint32_t counterBufferCount,
    const VkBuffer *pCounterBuffers,
    const VkDeviceSize *pCounterBufferOffsets) {
  vkCmdBeginTransformFeedbackEXT(mBuffer, firstCounterBuffer,
                                 counterBufferCount, pCounterBuffers,
                                 pCounterBufferOffsets);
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
void CommandPool::bind_shading_rate_image_nv(VkImageView imageView,
                                             VkImageLayout imageLayout) {
  vkCmdBindShadingRateImageNV(mBuffer, imageView, imageLayout);
}
void CommandPool::bind_transform_feedback_buffers_ext(
    uint32_t firstBinding, uint32_t bindingCount, const VkBuffer *pBuffers,
    const VkDeviceSize *pOffsets, const VkDeviceSize *pSizes) {
  vkCmdBindTransformFeedbackBuffersEXT(mBuffer, firstBinding, bindingCount,
                                       pBuffers, pOffsets, pSizes);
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
void CommandPool::build_acceleration_structure_nv(
    const VkAccelerationStructureInfoNV *pInfo, VkBuffer instanceData,
    VkDeviceSize instanceOffset, VkBool32 update, VkAccelerationStructureNV dst,
    VkAccelerationStructureNV src, VkBuffer scratch,
    VkDeviceSize scratchOffset) {
  vkCmdBuildAccelerationStructureNV(mBuffer, pInfo, instanceData,
                                    instanceOffset, update, dst, src, scratch,
                                    scratchOffset);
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
void CommandPool::copy_acceleration_structure_nv(
    VkAccelerationStructureNV dst, VkAccelerationStructureNV src,
    VkCopyAccelerationStructureModeKHR mode) {
  vkCmdCopyAccelerationStructureNV(mBuffer, dst, src, mode);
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
void CommandPool::debug_marker_begin_ext(
    const VkDebugMarkerMarkerInfoEXT *pMarkerInfo) {
  vkCmdDebugMarkerBeginEXT(mBuffer, pMarkerInfo);
}
void CommandPool::debug_marker_end_ext() { vkCmdDebugMarkerEndEXT(mBuffer); }
void CommandPool::debug_marker_insert_ext(
    const VkDebugMarkerMarkerInfoEXT *pMarkerInfo) {
  vkCmdDebugMarkerInsertEXT(mBuffer, pMarkerInfo);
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
void CommandPool::draw_indirect_byte_count_ext(uint32_t instanceCount,
                                               uint32_t firstInstance,
                                               VkBuffer counterBuffer,
                                               VkDeviceSize counterBufferOffset,
                                               uint32_t counterOffset,
                                               uint32_t vertexStride) {
  vkCmdDrawIndirectByteCountEXT(mBuffer, instanceCount, firstInstance,
                                counterBuffer, counterBufferOffset,
                                counterOffset, vertexStride);
}
void CommandPool::draw_indirect_count(VkBuffer buffer, VkDeviceSize offset,
                                      VkBuffer countBuffer,
                                      VkDeviceSize countBufferOffset,
                                      uint32_t maxDrawCount, uint32_t stride) {
  vkCmdDrawIndirectCount(mBuffer, buffer, offset, countBuffer,
                         countBufferOffset, maxDrawCount, stride);
}
void CommandPool::draw_mesh_tasks_indirect_count_nv(
    VkBuffer buffer, VkDeviceSize offset, VkBuffer countBuffer,
    VkDeviceSize countBufferOffset, uint32_t maxDrawCount, uint32_t stride) {
  vkCmdDrawMeshTasksIndirectCountNV(mBuffer, buffer, offset, countBuffer,
                                    countBufferOffset, maxDrawCount, stride);
}
void CommandPool::draw_mesh_tasks_indirect_nv(VkBuffer buffer,
                                              VkDeviceSize offset,
                                              uint32_t drawCount,
                                              uint32_t stride) {
  vkCmdDrawMeshTasksIndirectNV(mBuffer, buffer, offset, drawCount, stride);
}
void CommandPool::draw_mesh_tasks_nv(uint32_t taskCount, uint32_t firstTask) {
  vkCmdDrawMeshTasksNV(mBuffer, taskCount, firstTask);
}
void CommandPool::end_conditional_rendering_ext() {
  vkCmdEndConditionalRenderingEXT(mBuffer);
}
void CommandPool::end_debug_utils_label_ext() {
  vkCmdEndDebugUtilsLabelEXT(mBuffer);
}
void CommandPool::end_query(VkQueryPool queryPool, uint32_t query) {
  vkCmdEndQuery(mBuffer, queryPool, query);
}
void CommandPool::end_query_indexed_ext(VkQueryPool queryPool, uint32_t query,
                                        uint32_t index) {
  vkCmdEndQueryIndexedEXT(mBuffer, queryPool, query, index);
}
void CommandPool::end_render_pass() { vkCmdEndRenderPass(mBuffer); }
void CommandPool::end_render_pass2(const VkSubpassEndInfo *pSubpassEndInfo) {
  vkCmdEndRenderPass2(mBuffer, pSubpassEndInfo);
}
void CommandPool::end_transform_feedback_ext(
    uint32_t firstCounterBuffer, uint32_t counterBufferCount,
    const VkBuffer *pCounterBuffers,
    const VkDeviceSize *pCounterBufferOffsets) {
  vkCmdEndTransformFeedbackEXT(mBuffer, firstCounterBuffer, counterBufferCount,
                               pCounterBuffers, pCounterBufferOffsets);
}
void CommandPool::execute_commands(uint32_t commandBufferCount,
                                   const VkCommandBuffer *pCommandBuffers) {
  vkCmdExecuteCommands(mBuffer, commandBufferCount, pCommandBuffers);
}
void CommandPool::fill_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                              VkDeviceSize size, uint32_t data) {
  vkCmdFillBuffer(mBuffer, dstBuffer, dstOffset, size, data);
}
void CommandPool::insert_debug_utils_label_ext(
    const VkDebugUtilsLabelEXT *pLabelInfo) {
  vkCmdInsertDebugUtilsLabelEXT(mBuffer, pLabelInfo);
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
void CommandPool::push_descriptor_set_khr(
    VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout,
    uint32_t set, uint32_t descriptorWriteCount,
    const VkWriteDescriptorSet *pDescriptorWrites) {
  vkCmdPushDescriptorSetKHR(mBuffer, pipelineBindPoint, layout, set,
                            descriptorWriteCount, pDescriptorWrites);
}
void CommandPool::push_descriptor_set_with_template_khr(
    const VkPushDescriptorSetWithTemplateInfo
        *pPushDescriptorSetWithTemplateInfo) {
  vkCmdPushDescriptorSetWithTemplate2KHR(mBuffer,
                                         pPushDescriptorSetWithTemplateInfo);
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
void CommandPool::set_checkpoint_nv(const void *pCheckpointMarker) {
  vkCmdSetCheckpointNV(mBuffer, pCheckpointMarker);
}
void CommandPool::set_coarse_sample_order_nv(
    VkCoarseSampleOrderTypeNV sampleOrderType, uint32_t customSampleOrderCount,
    const VkCoarseSampleOrderCustomNV *pCustomSampleOrders) {
  vkCmdSetCoarseSampleOrderNV(mBuffer, sampleOrderType, customSampleOrderCount,
                              pCustomSampleOrders);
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
void CommandPool::set_discard_rectangle_ext(
    uint32_t firstDiscardRectangle, uint32_t discardRectangleCount,
    const VkRect2D *pDiscardRectangles) {
  vkCmdSetDiscardRectangleEXT(mBuffer, firstDiscardRectangle,
                              discardRectangleCount, pDiscardRectangles);
}
void CommandPool::set_event(VkEvent event, VkPipelineStageFlags stageMask) {
  vkCmdSetEvent(mBuffer, event, stageMask);
}
void CommandPool::set_exclusive_scissor_nv(uint32_t firstExclusiveScissor,
                                           uint32_t exclusiveScissorCount,
                                           const VkRect2D *pExclusiveScissors) {
  vkCmdSetExclusiveScissorNV(mBuffer, firstExclusiveScissor,
                             exclusiveScissorCount, pExclusiveScissors);
}
void CommandPool::set_line_stipple_ext(uint32_t lineStippleFactor,
                                       uint16_t lineStipplePattern) {
  vkCmdSetLineStippleEXT(mBuffer, lineStippleFactor, lineStipplePattern);
}
void CommandPool::set_line_width(float lineWidth) {
  vkCmdSetLineWidth(mBuffer, lineWidth);
}
void CommandPool::set_performance_marker_intel(
    const VkPerformanceMarkerInfoINTEL *pMarkerInfo) {
  vkCmdSetPerformanceMarkerINTEL(mBuffer, pMarkerInfo);
}
void CommandPool::set_performance_override_intel(
    const VkPerformanceOverrideInfoINTEL *pOverrideInfo) {
  vkCmdSetPerformanceOverrideINTEL(mBuffer, pOverrideInfo);
}
void CommandPool::set_performance_stream_marker_intel(
    const VkPerformanceStreamMarkerInfoINTEL *pMarkerInfo) {
  vkCmdSetPerformanceStreamMarkerINTEL(mBuffer, pMarkerInfo);
}
void CommandPool::set_sample_locations_ext(
    const VkSampleLocationsInfoEXT *pSampleLocationsInfo) {
  vkCmdSetSampleLocationsEXT(mBuffer, pSampleLocationsInfo);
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
void CommandPool::set_viewport_shading_rate_palette_nv(
    uint32_t firstViewport, uint32_t viewportCount,
    const VkShadingRatePaletteNV *pShadingRatePalettes) {
  vkCmdSetViewportShadingRatePaletteNV(mBuffer, firstViewport, viewportCount,
                                       pShadingRatePalettes);
}
void CommandPool::set_viewport_w_scaling_nv(
    uint32_t firstViewport, uint32_t viewportCount,
    const VkViewportWScalingNV *pViewportWScalings) {
  vkCmdSetViewportWScalingNV(mBuffer, firstViewport, viewportCount,
                             pViewportWScalings);
}
void CommandPool::trace_rays_nv(
    VkBuffer raygenShaderBindingTableBuffer,
    VkDeviceSize raygenShaderBindingOffset,
    VkBuffer missShaderBindingTableBuffer, VkDeviceSize missShaderBindingOffset,
    VkDeviceSize missShaderBindingStride, VkBuffer hitShaderBindingTableBuffer,
    VkDeviceSize hitShaderBindingOffset, VkDeviceSize hitShaderBindingStride,
    VkBuffer callableShaderBindingTableBuffer,
    VkDeviceSize callableShaderBindingOffset,
    VkDeviceSize callableShaderBindingStride, uint32_t width, uint32_t height,
    uint32_t depth) {
  vkCmdTraceRaysNV(mBuffer, raygenShaderBindingTableBuffer,
                   raygenShaderBindingOffset, missShaderBindingTableBuffer,
                   missShaderBindingOffset, missShaderBindingStride,
                   hitShaderBindingTableBuffer, hitShaderBindingOffset,
                   hitShaderBindingStride, callableShaderBindingTableBuffer,
                   callableShaderBindingOffset, callableShaderBindingStride,
                   width, height, depth);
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
void CommandPool::write_acceleration_structures_properties_nv(
    uint32_t accelerationStructureCount,
    const VkAccelerationStructureNV *pAccelerationStructures,
    VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery) {
  vkCmdWriteAccelerationStructuresPropertiesNV(
      mBuffer, accelerationStructureCount, pAccelerationStructures, queryType,
      queryPool, firstQuery);
}
void CommandPool::write_buffer_marker_amd(VkPipelineStageFlagBits pipelineStage,
                                          VkBuffer dstBuffer,
                                          VkDeviceSize dstOffset,
                                          uint32_t marker) {
  vkCmdWriteBufferMarkerAMD(mBuffer, pipelineStage, dstBuffer, dstOffset,
                            marker);
}
void CommandPool::write_timestamp(VkPipelineStageFlagBits pipelineStage,
                                  VkQueryPool queryPool, uint32_t query) {
  vkCmdWriteTimestamp(mBuffer, pipelineStage, queryPool, query);
}