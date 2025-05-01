#pragma once

#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

class CommandPool : public HasVulkanRenderer {

  VkCommandPool mPool;
  VkCommandBuffer mBuffer;

protected:
  CommandPool() {};

public:
  static CommandPool *create(std::shared_ptr<VulkanRenderer> r);
  ~CommandPool();

  void record(uint32_t imageIndex);

  void begin_conditional_rendering_ext(
      const VkConditionalRenderingBeginInfoEXT *pConditionalRenderingBegin);
  void begin_debug_utils_label_ext(const VkDebugUtilsLabelEXT *pLabelInfo);
  void begin_query(VkQueryPool queryPool, uint32_t query,
                   VkQueryControlFlags flags);
  void begin_query_indexed_ext(VkQueryPool queryPool, uint32_t query,
                               VkQueryControlFlags flags, uint32_t index);
  void begin_render_pass(const VkRenderPassBeginInfo *pRenderPassBegin,
                         VkSubpassContents contents);
  void begin_render_pass2(const VkRenderPassBeginInfo *pRenderPassBegin,
                          const VkSubpassBeginInfo *pSubpassBeginInfo);
  void begin_transform_feedback_ext(uint32_t firstCounterBuffer,
                                    uint32_t counterBufferCount,
                                    const VkBuffer *pCounterBuffers,
                                    const VkDeviceSize *pCounterBufferOffsets);
  void bind_descriptor_sets(VkPipelineBindPoint pipelineBindPoint,
                            VkPipelineLayout layout, uint32_t firstSet,
                            uint32_t descriptorSetCount,
                            const VkDescriptorSet *pDescriptorSets,
                            uint32_t dynamicOffsetCount,
                            const uint32_t *pDynamicOffsets);
  void bind_index_buffer(VkBuffer buffer, VkDeviceSize offset,
                         VkIndexType indexType);
  void bind_pipeline(VkPipelineBindPoint pipelineBindPoint,
                     VkPipeline pipeline);
  void bind_shading_rate_image_nv(VkImageView imageView,
                                  VkImageLayout imageLayout);
  void bind_transform_feedback_buffers_ext(uint32_t firstBinding,
                                           uint32_t bindingCount,
                                           const VkBuffer *pBuffers,
                                           const VkDeviceSize *pOffsets,
                                           const VkDeviceSize *pSizes);
  void bind_vertex_buffers(uint32_t firstBinding, uint32_t bindingCount,
                           const VkBuffer *pBuffers,
                           const VkDeviceSize *pOffsets);
  void blit_image(VkImage srcImage, VkImageLayout srcImageLayout,
                  VkImage dstImage, VkImageLayout dstImageLayout,
                  uint32_t regionCount, const VkImageBlit *pRegions,
                  VkFilter filter);
  void build_acceleration_structure_nv(
      const VkAccelerationStructureInfoNV *pInfo, VkBuffer instanceData,
      VkDeviceSize instanceOffset, VkBool32 update,
      VkAccelerationStructureNV dst, VkAccelerationStructureNV src,
      VkBuffer scratch, VkDeviceSize scratchOffset);
  void clear_attachments(uint32_t attachmentCount,
                         const VkClearAttachment *pAttachments,
                         uint32_t rectCount, const VkClearRect *pRects);
  void clear_color_image(VkImage image, VkImageLayout imageLayout,
                         const VkClearColorValue *pColor, uint32_t rangeCount,
                         const VkImageSubresourceRange *pRanges);
  void clear_depth_stencil_image(VkImage image, VkImageLayout imageLayout,
                                 const VkClearDepthStencilValue *pDepthStencil,
                                 uint32_t rangeCount,
                                 const VkImageSubresourceRange *pRanges);
  void copy_acceleration_structure_nv(VkAccelerationStructureNV dst,
                                      VkAccelerationStructureNV src,
                                      VkCopyAccelerationStructureModeKHR mode);
  void copy_buffer(VkBuffer srcBuffer, VkBuffer dstBuffer, uint32_t regionCount,
                   const VkBufferCopy *pRegions);
  void copy_buffer_to_image(VkBuffer srcBuffer, VkImage dstImage,
                            VkImageLayout dstImageLayout, uint32_t regionCount,
                            const VkBufferImageCopy *pRegions);
  void copy_image(VkImage srcImage, VkImageLayout srcImageLayout,
                  VkImage dstImage, VkImageLayout dstImageLayout,
                  uint32_t regionCount, const VkImageCopy *pRegions);
  void copy_image_to_buffer(VkImage srcImage, VkImageLayout srcImageLayout,
                            VkBuffer dstBuffer, uint32_t regionCount,
                            const VkBufferImageCopy *pRegions);
  void copy_query_pool_results(VkQueryPool queryPool, uint32_t firstQuery,
                               uint32_t queryCount, VkBuffer dstBuffer,
                               VkDeviceSize dstOffset, VkDeviceSize stride,
                               VkQueryResultFlags flags);
  void debug_marker_begin_ext(const VkDebugMarkerMarkerInfoEXT *pMarkerInfo);
  void debug_marker_end_ext();
  void debug_marker_insert_ext(const VkDebugMarkerMarkerInfoEXT *pMarkerInfo);
  void dispatch(uint32_t groupCountX, uint32_t groupCountY,
                uint32_t groupCountZ);
  void dispatch_base(uint32_t baseGroupX, uint32_t baseGroupY,
                     uint32_t baseGroupZ, uint32_t groupCountX,
                     uint32_t groupCountY, uint32_t groupCountZ);
  void dispatch_indirect(VkBuffer buffer, VkDeviceSize offset);
  void draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex,
            uint32_t firstInstance);
  void draw_indexed(uint32_t indexCount, uint32_t instanceCount,
                    uint32_t firstIndex, int32_t vertexOffset,
                    uint32_t firstInstance);
  void draw_indexed_indirect(VkBuffer buffer, VkDeviceSize offset,
                             uint32_t drawCount, uint32_t stride);
  void draw_indexed_indirect_count(VkBuffer buffer, VkDeviceSize offset,
                                   VkBuffer countBuffer,
                                   VkDeviceSize countBufferOffset,
                                   uint32_t maxDrawCount, uint32_t stride);
  void draw_indirect(VkBuffer buffer, VkDeviceSize offset, uint32_t drawCount,
                     uint32_t stride);
  void draw_indirect_byte_count_ext(uint32_t instanceCount,
                                    uint32_t firstInstance,
                                    VkBuffer counterBuffer,
                                    VkDeviceSize counterBufferOffset,
                                    uint32_t counterOffset,
                                    uint32_t vertexStride);
  void draw_indirect_count(VkBuffer buffer, VkDeviceSize offset,
                           VkBuffer countBuffer, VkDeviceSize countBufferOffset,
                           uint32_t maxDrawCount, uint32_t stride);
  void draw_mesh_tasks_indirect_count_nv(VkBuffer buffer, VkDeviceSize offset,
                                         VkBuffer countBuffer,
                                         VkDeviceSize countBufferOffset,
                                         uint32_t maxDrawCount,
                                         uint32_t stride);
  void draw_mesh_tasks_indirect_nv(VkBuffer buffer, VkDeviceSize offset,
                                   uint32_t drawCount, uint32_t stride);
  void draw_mesh_tasks_nv(uint32_t taskCount, uint32_t firstTask);
  void end_conditional_rendering_ext();
  void end_debug_utils_label_ext();
  void end_query(VkQueryPool queryPool, uint32_t query);
  void end_query_indexed_ext(VkQueryPool queryPool, uint32_t query,
                             uint32_t index);
  void end_render_pass();
  void end_render_pass2(const VkSubpassEndInfo *pSubpassEndInfo);
  void end_transform_feedback_ext(uint32_t firstCounterBuffer,
                                  uint32_t counterBufferCount,
                                  const VkBuffer *pCounterBuffers,
                                  const VkDeviceSize *pCounterBufferOffsets);
  void execute_commands(uint32_t commandBufferCount,
                        const VkCommandBuffer *pCommandBuffers);
  void fill_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                   VkDeviceSize size, uint32_t data);
  void insert_debug_utils_label_ext(const VkDebugUtilsLabelEXT *pLabelInfo);
  void next_subpass(VkSubpassContents contents);
  void next_subpass2(const VkSubpassBeginInfo *pSubpassBeginInfo,
                     const VkSubpassEndInfo *pSubpassEndInfo);
  void pipeline_barrier(VkPipelineStageFlags srcStageMask,
                        VkPipelineStageFlags dstStageMask,
                        VkDependencyFlags dependencyFlags,
                        uint32_t memoryBarrierCount,
                        const VkMemoryBarrier *pMemoryBarriers,
                        uint32_t bufferMemoryBarrierCount,
                        const VkBufferMemoryBarrier *pBufferMemoryBarriers,
                        uint32_t imageMemoryBarrierCount,
                        const VkImageMemoryBarrier *pImageMemoryBarriers);
  void push_constants(VkPipelineLayout layout, VkShaderStageFlags stageFlags,
                      uint32_t offset, uint32_t size, const void *pValues);
  void push_descriptor_set_khr(VkPipelineBindPoint pipelineBindPoint,
                               VkPipelineLayout layout, uint32_t set,
                               uint32_t descriptorWriteCount,
                               const VkWriteDescriptorSet *pDescriptorWrites);
  void push_descriptor_set_with_template_khr(
      const VkPushDescriptorSetWithTemplateInfo
          *pPushDescriptorSetWithTemplateInfo);
  void reset_event(VkEvent event, VkPipelineStageFlags stageMask);
  void reset_query_pool(VkQueryPool queryPool, uint32_t firstQuery,
                        uint32_t queryCount);
  void resolve_image(VkImage srcImage, VkImageLayout srcImageLayout,
                     VkImage dstImage, VkImageLayout dstImageLayout,
                     uint32_t regionCount, const VkImageResolve *pRegions);
  void set_blend_constants(const float *blendConstants);
  void set_checkpoint_nv(const void *pCheckpointMarker);
  void set_coarse_sample_order_nv(
      VkCoarseSampleOrderTypeNV sampleOrderType,
      uint32_t customSampleOrderCount,
      const VkCoarseSampleOrderCustomNV *pCustomSampleOrders);
  void set_depth_bias(float depthBiasConstantFactor, float depthBiasClamp,
                      float depthBiasSlopeFactor);
  void set_depth_bounds(float minDepthBounds, float maxDepthBounds);
  void set_device_mask(uint32_t deviceMask);
  void set_discard_rectangle_ext(uint32_t firstDiscardRectangle,
                                 uint32_t discardRectangleCount,
                                 const VkRect2D *pDiscardRectangles);
  void set_event(VkEvent event, VkPipelineStageFlags stageMask);
  void set_exclusive_scissor_nv(uint32_t firstExclusiveScissor,
                                uint32_t exclusiveScissorCount,
                                const VkRect2D *pExclusiveScissors);
  void set_line_stipple_ext(uint32_t lineStippleFactor,
                            uint16_t lineStipplePattern);
  void set_line_width(float lineWidth);
  void
  set_performance_marker_intel(const VkPerformanceMarkerInfoINTEL *pMarkerInfo);
  void set_performance_override_intel(
      const VkPerformanceOverrideInfoINTEL *pOverrideInfo);
  void set_performance_stream_marker_intel(
      const VkPerformanceStreamMarkerInfoINTEL *pMarkerInfo);
  void set_sample_locations_ext(
      const VkSampleLocationsInfoEXT *pSampleLocationsInfo);
  void set_scissor(uint32_t firstScissor, uint32_t scissorCount,
                   const VkRect2D *pScissors);
  void set_stencil_compare_mask(VkStencilFaceFlags faceMask,
                                uint32_t compareMask);
  void set_stencil_reference(VkStencilFaceFlags faceMask, uint32_t reference);
  void set_stencil_write_mask(VkStencilFaceFlags faceMask, uint32_t writeMask);
  void set_viewport(uint32_t firstViewport, uint32_t viewportCount,
                    const VkViewport *pViewports);
  void set_viewport_shading_rate_palette_nv(
      uint32_t firstViewport, uint32_t viewportCount,
      const VkShadingRatePaletteNV *pShadingRatePalettes);
  void
  set_viewport_w_scaling_nv(uint32_t firstViewport, uint32_t viewportCount,
                            const VkViewportWScalingNV *pViewportWScalings);
  void trace_rays_nv(VkBuffer raygenShaderBindingTableBuffer,
                     VkDeviceSize raygenShaderBindingOffset,
                     VkBuffer missShaderBindingTableBuffer,
                     VkDeviceSize missShaderBindingOffset,
                     VkDeviceSize missShaderBindingStride,
                     VkBuffer hitShaderBindingTableBuffer,
                     VkDeviceSize hitShaderBindingOffset,
                     VkDeviceSize hitShaderBindingStride,
                     VkBuffer callableShaderBindingTableBuffer,
                     VkDeviceSize callableShaderBindingOffset,
                     VkDeviceSize callableShaderBindingStride, uint32_t width,
                     uint32_t height, uint32_t depth);
  void update_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                     VkDeviceSize dataSize, const void *pData);
  void wait_events(uint32_t eventCount, const VkEvent *pEvents,
                   VkPipelineStageFlags srcStageMask,
                   VkPipelineStageFlags dstStageMask,
                   uint32_t memoryBarrierCount,
                   const VkMemoryBarrier *pMemoryBarriers,
                   uint32_t bufferMemoryBarrierCount,
                   const VkBufferMemoryBarrier *pBufferMemoryBarriers,
                   uint32_t imageMemoryBarrierCount,
                   const VkImageMemoryBarrier *pImageMemoryBarriers);
  void write_acceleration_structures_properties_nv(
      uint32_t accelerationStructureCount,
      const VkAccelerationStructureNV *pAccelerationStructures,
      VkQueryType queryType, VkQueryPool queryPool, uint32_t firstQuery);
  void write_buffer_marker_amd(VkPipelineStageFlagBits pipelineStage,
                               VkBuffer dstBuffer, VkDeviceSize dstOffset,
                               uint32_t marker);
  void write_timestamp(VkPipelineStageFlagBits pipelineStage,
                       VkQueryPool queryPool, uint32_t query);
};