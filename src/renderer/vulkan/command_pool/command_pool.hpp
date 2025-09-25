#pragma once

#include "../texture/texture.hpp"
#include "../vulkan.hpp"
#include <vector>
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
  void begin_command_buffer(VkCommandBufferBeginInfo *beginInfo,
                            uint32_t imageIndex);
  void end_command_buffer();
  void reset_command_buffer();

  void transition_image_vtex(VulkanTexture *tex, VkImageLayout newLayout);
  void transition_image_swapchain(SwapchainImage *tex, VkImageLayout newLayout);

  void untransition_image_vtex(VulkanTexture *tex);
  void untransition_image_swapchain(SwapchainImage *tex);

  void begin_query(VkQueryPool queryPool, uint32_t query,
                   VkQueryControlFlags flags);

  void begin_render_pass(const VkRenderPassBeginInfo *pRenderPassBegin,
                         VkSubpassContents contents);
  void begin_render_pass2(const VkRenderPassBeginInfo *pRenderPassBegin,
                          const VkSubpassBeginInfo *pSubpassBeginInfo);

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

  void bind_vertex_buffers(uint32_t firstBinding, uint32_t bindingCount,
                           const VkBuffer *pBuffers,
                           const VkDeviceSize *pOffsets);
  void blit_image(VkImage srcImage, VkImageLayout srcImageLayout,
                  VkImage dstImage, VkImageLayout dstImageLayout,
                  uint32_t regionCount, const VkImageBlit *pRegions,
                  VkFilter filter);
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
  void draw_indirect_count(VkBuffer buffer, VkDeviceSize offset,
                           VkBuffer countBuffer, VkDeviceSize countBufferOffset,
                           uint32_t maxDrawCount, uint32_t stride);
  void end_query(VkQueryPool queryPool, uint32_t query);
  void end_render_pass();
  void end_render_pass2(const VkSubpassEndInfo *pSubpassEndInfo);
  void execute_commands(uint32_t commandBufferCount,
                        const VkCommandBuffer *pCommandBuffers);
  void fill_buffer(VkBuffer dstBuffer, VkDeviceSize dstOffset,
                   VkDeviceSize size, uint32_t data);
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
  void reset_event(VkEvent event, VkPipelineStageFlags stageMask);
  void reset_query_pool(VkQueryPool queryPool, uint32_t firstQuery,
                        uint32_t queryCount);
  void resolve_image(VkImage srcImage, VkImageLayout srcImageLayout,
                     VkImage dstImage, VkImageLayout dstImageLayout,
                     uint32_t regionCount, const VkImageResolve *pRegions);
  void set_blend_constants(const float *blendConstants);
  void set_depth_bias(float depthBiasConstantFactor, float depthBiasClamp,
                      float depthBiasSlopeFactor);
  void set_depth_bounds(float minDepthBounds, float maxDepthBounds);
  void set_device_mask(uint32_t deviceMask);
  void set_event(VkEvent event, VkPipelineStageFlags stageMask);
  void set_line_width(float lineWidth);
  void set_scissor(uint32_t firstScissor, uint32_t scissorCount,
                   const VkRect2D *pScissors);
  void set_stencil_compare_mask(VkStencilFaceFlags faceMask,
                                uint32_t compareMask);
  void set_stencil_reference(VkStencilFaceFlags faceMask, uint32_t reference);
  void set_stencil_write_mask(VkStencilFaceFlags faceMask, uint32_t writeMask);
  void set_viewport(uint32_t firstViewport, uint32_t viewportCount,
                    const VkViewport *pViewports);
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
  void write_timestamp(VkPipelineStageFlagBits pipelineStage,
                       VkQueryPool queryPool, uint32_t query);
};
