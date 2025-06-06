#include "texture.hpp"
#include "../command_pool/command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "../shader/shader.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

const auto now = std::chrono::system_clock::now();

Texture *VulkanRenderer::load_texture(std::string fileName) {
  auto tex = this->load_texture_from_image(Image::from_file(fileName));
  // auto vtexture = reinterpret_cast<VulkanTexture *>(tex);

  // mCommandPool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
  //                                VK_IMAGE_LAYOUT_GENERAL);

  return tex;
};

Texture *VulkanRenderer::load_texture_from_image(Image image) {
  uint32_t imWidth = image.width();
  uint32_t imHeight = image.height();

  std::vector<uint8_t> imageData = image.as_slice();

  VkImageCreateInfo imgInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = VK_FORMAT_R8G8B8A8_SRGB,
      .extent =
          (VkExtent3D){
              .width = imWidth,
              .height = imHeight,
              .depth = 1,
          },
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .tiling = VK_IMAGE_TILING_OPTIMAL,
      // .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
      // VK_IMAGE_USAGE_SAMPLED_BIT,
      .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
               VK_IMAGE_USAGE_TRANSFER_DST_BIT,
      .sharingMode = VK_SHARING_MODE_EXCLUSIVE,

      // ignored because sharing mode isn't set to concurrent.
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = nullptr,

      .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  };

  VmaAllocationCreateInfo allocInfo{
      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
      .usage = VMA_MEMORY_USAGE_AUTO,
  };

  VkImage vk_img;
  VmaAllocation alloc;

  if (vmaCreateImage(mAllocator, &imgInfo, &allocInfo, &vk_img, &alloc,
                     nullptr) != VK_SUCCESS) {
    panic("image creation failed\n");
  }

  VulkanTexture *tex = new VulkanTexture(this, vk_img, Vec2(imWidth, imHeight),
                                         VK_FORMAT_R8G8B8A8_SRGB);

  tex->mAllocation = alloc;

  update_texture(tex, imageData);

  mLoadedTextures.push_back(tex);

  return tex;
};

void VulkanTexture::set_shader(Shader *shader) {
  auto device = mRenderer->setup()->logical_device();
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

  this->mDrawFunc = draw_quad;
  mShader = shader;

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    auto img = reinterpret_cast<VulkanTexture *>(mRenderer->mFrametextures[i]);

    VkImageView attachments[] = {img->mImageView};

    VkFramebufferCreateInfo framebufferInfo{
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .attachmentCount = 1,
        .pAttachments = attachments,
        .width = (uint32_t)img->width(),
        .height = (uint32_t)img->height(),
        .layers = 1,
    };
    if (vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                            &this->mFramebuffers[i]) != VK_SUCCESS) {
      panic("failed to create framebuffer!");
    }
  }

  desc_setup();
}

// semi-constant info for load_texture_blank.
VkImageCreateInfo gLoadTextureBlank_ImgInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = VK_FORMAT_B8G8R8A8_SRGB,
    .extent =
        (VkExtent3D){
            .width = 0,  // These are set when the load_texture_blank function
                         // actually activates.
            .height = 0, // These are set when the load_texture_blank function
                         // actually activates.
            .depth = 1,
        },
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_OPTIMAL,
    .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
             VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
             VK_IMAGE_USAGE_TRANSFER_DST_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,

    // ignored because sharing mode isn't set to concurrent.
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,

    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
};

VmaAllocationCreateInfo gLoadTextureBlank_AllocInfo{
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO,
};

/// !!!
/// Due to being called up to 10 times whenever the window is resized, this is a
/// performance sensitive function. If you (Gavin, you, hi Gavin) modify this,
/// make sure you stick this into Ghidra and confirm that the resulting
/// assembly/decompiled code is not too big.
/// !!!
Texture *VulkanRenderer::load_texture_blank(uint32_t width, uint32_t height) {
  int imageSize = width * height * 4 * sizeof(uint8_t);
  uint8_t *imageData = (uint8_t *)malloc(imageSize);

  gLoadTextureBlank_ImgInfo.extent.width = width;
  gLoadTextureBlank_ImgInfo.extent.height = height;

  VkImage vk_img;
  VmaAllocation alloc;

  if (vmaCreateImage(mAllocator, &gLoadTextureBlank_ImgInfo,
                     &gLoadTextureBlank_AllocInfo, &vk_img, &alloc,
                     nullptr) != VK_SUCCESS) {
    panic("failed to create blank texture!");
  };

  VulkanTexture *tex = new VulkanTexture(this, vk_img, Vec2(width, height),
                                         VK_FORMAT_B8G8R8A8_SRGB);

  tex->mAllocation = alloc;

  update_texture(tex, std::vector<uint8_t>(imageData, imageData + imageSize));

  return tex;
};

VulkanTexture::VulkanTexture(VulkanRenderer *renderer, VkImage img,
                             Vec2 geometry, VkFormat format)
    : mGeometry(geometry), mRenderer(renderer), mImage(img) {
  auto setup = mRenderer->setup();
  auto device = setup->logical_device();
  auto physDevice = setup->physical_device();

  VkImageViewCreateInfo viewCreateInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .image = mImage,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = format,
      .subresourceRange =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },

  };
  if (vkCreateImageView(device, &viewCreateInfo, nullptr, &mImageView) !=
      VK_SUCCESS) {
    panic("failed to create image view");
  }

  // get the max Anisotropy (+ whether the gpu supports it)
  VkPhysicalDeviceFeatures supportedFeatures;
  VkPhysicalDeviceProperties props;

  vkGetPhysicalDeviceProperties(physDevice, &props);
  vkGetPhysicalDeviceFeatures(physDevice, &supportedFeatures);

  float maxSamplerAnisotropy = props.limits.maxSamplerAnisotropy;

  // Create the texture's sampler
  VkFilter filter = VK_FILTER_NEAREST;
  VkSamplerAddressMode addressMode = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;

  VkSamplerCreateInfo samplerInfo{
      .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
      .magFilter = filter,
      .minFilter = filter,

      .addressModeU = addressMode,
      .addressModeV = addressMode,
      .addressModeW = addressMode,

      // we wanna enable anistropy based on whether the gpu supports it.
      // ...which it most likely does. but we can technically live with out it
      // so fuck it we'll allow it to be optional.
      .anisotropyEnable = supportedFeatures.samplerAnisotropy,
      .maxAnisotropy = maxSamplerAnisotropy,

      .borderColor = VK_BORDER_COLOR_INT_TRANSPARENT_BLACK,

      // false if we want 0..1 for texture coordinates, true if we want
      // 0..texSize.
      .unnormalizedCoordinates = VK_FALSE,

      // we do not care about shadow maps
      .compareEnable = VK_FALSE,

      // we do not care about mipmapping
      .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
      .mipLodBias = 0.0f,
      .minLod = 0.0f,
      .maxLod = 0.0f,
  };

  if (vkCreateSampler(device, &samplerInfo, nullptr, &mSampler) != VK_SUCCESS) {
    panic("failed to create sampler");
  }
}

void VulkanRenderer::update_texture(Texture *texture,
                                    std::vector<uint8_t> imageData) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);
  void *data;
  vmaMapMemory(mAllocator, vtexture->mAllocation, &data);
  memcpy(data, imageData.data(), imageData.size());
  vmaUnmapMemory(mAllocator, vtexture->mAllocation);
};

int VulkanTexture::width() { return mGeometry.x; };
int VulkanTexture::height() { return mGeometry.y; };
PixelFormat VulkanTexture::format() { return mFormat; };
void VulkanTexture::set_filter(TextureFilter filter) { mFilter = filter; };
void VulkanTexture::set_wrap(TextureWrap wrap) { mWrap = wrap; };

VulkanTexture::~VulkanTexture() {
  auto device = mRenderer->setup()->logical_device();
  vmaDestroyImage(mRenderer->allocator(), mImage, nullptr);
  vkDestroySampler(device, mSampler, nullptr);
  vkDestroyImageView(device, mImageView, nullptr);
}

void VulkanTexture::draw_blip(VulkanTexture *self, VulkanTexture *dstImage,
                              Rectangle source, Rectangle dest, Vec2 origin,
                              float rotation, Color tint) {
  auto command_pool = self->mRenderer->command_pool();

  command_pool->transition_image(self->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  command_pool->transition_image(dstImage->mImage, VK_IMAGE_LAYOUT_GENERAL,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  VkImageBlit blitRegion{.srcSubresource =
                             {
                                 .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                 .mipLevel = 0,
                                 .baseArrayLayer = 0,
                                 .layerCount = 1,
                             },

                         .srcOffsets =
                             {
                                 {
                                     .x = (int32_t)(source.width + source.x),
                                     .y = (int32_t)(source.height + source.y),
                                     .z = 0,
                                 },
                                 {
                                     .x = (int32_t)source.x,
                                     .y = (int32_t)source.y,
                                     .z = 1,
                                 },
                             },

                         .dstSubresource =
                             {
                                 .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                                 .mipLevel = 0,
                                 .baseArrayLayer = 0,
                                 .layerCount = 1,
                             },

                         .dstOffsets = {
                             {
                                 .x = (int32_t)(dest.width + dest.x),
                                 .y = (int32_t)(dest.height + dest.y),
                                 .z = 0,
                             },
                             {
                                 .x = (int32_t)dest.x,
                                 .y = (int32_t)dest.y,
                                 .z = 1,
                             },
                         }};

  command_pool->blit_image(
      self->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dstImage->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);

  command_pool->transition_image(self->mImage,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                 VK_IMAGE_LAYOUT_GENERAL);

  command_pool->transition_image(dstImage->mImage,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
};

void VulkanTexture::draw_quad(VulkanTexture *self, VulkanTexture *dstImage,
                              Rectangle source, Rectangle dest, Vec2 origin,
                              float rotation, Color tint) {
  auto command_pool = self->mRenderer->command_pool();
  auto extent = self->mRenderer->swapchain()->extent();
  auto vshader = reinterpret_cast<VulkanShader *>(self->mShader);
  auto image_index = self->mRenderer->image_index();

  auto dstWidth = dstImage->width() / 2.0;
  auto dstHeight = dstImage->height() / 2.0;
  auto x = (dest.x / dstWidth) - 1.0f;
  auto y = (dest.y / dstHeight) - 1.0f;
  auto w = (dest.width / dstWidth);
  auto h = (dest.height / dstHeight);

  std::vector<Vertex> verts = {
      Vertex(Vec2(x, y), Vec3(1.0f, 0.0f, 0.0f), Vec2(0.0f, 0.0f)),
      Vertex(Vec2(x + w, y), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 0.0f)),
      Vertex(Vec2(x + w, y + h), Vec3(0.0f, 0.0f, 1.0f), Vec2(1.0f, 1.0f)),
      Vertex(Vec2(x, y + h), Vec3(1.0f, 1.0f, 1.0f), Vec2(0.0f, 1.0f)),
  };
  if (verts != self->mSavedVertices) {
    vkDeviceWaitIdle(self->mRenderer->setup()->logical_device());

    if (self->mBuffer != NULL) {
      delete self->mBuffer;
    }
    self->mBuffer = new VertexBuffer(self->mRenderer, verts);
    self->mSavedVertices = verts;
  }

  VkBuffer vertexBuffers[] = {self->mBuffer->vertex_buffer()->inner()};
  VkDeviceSize offsets[] = {0};
  VkBuffer indexBuffer = self->mBuffer->indice_buffer()->inner();

  command_pool->bind_vertex_buffers(0, 1, vertexBuffers, offsets);
  command_pool->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

  command_pool->bind_descriptor_sets(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                     vshader->mPipelineLayout, 0, 1,
                                     &self->mDescSets.at(0), 0, nullptr);

  command_pool->draw_indexed(6, 1, 0, 0, 0);
};

void VulkanTexture::desc_setup() {
  auto device = this->mRenderer->setup()->logical_device();

  VkDescriptorSetLayoutBinding layoutBinding = {
      .binding = 0,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = 1,
      .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
      .pImmutableSamplers = nullptr,
  };

  VkDescriptorSetLayoutCreateInfo descLayoutInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .bindingCount = 1,
      .pBindings = &layoutBinding,
  };

  this->mDescLayouts.resize(1);
  if (vkCreateDescriptorSetLayout(device, &descLayoutInfo, nullptr,
                                  &this->mDescLayouts[0]) != VK_SUCCESS) {
    panic("failed to create descriptor set layout");
  }

  VkDescriptorPoolSize poolSize{
      .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = 1,
  };

  VkDescriptorPoolCreateInfo poolCreate{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .maxSets = 1,
      .poolSizeCount = 1,
      .pPoolSizes = &poolSize,
  };

  if (vkCreateDescriptorPool(device, &poolCreate, nullptr, &mDescPool) !=
      VK_SUCCESS) {
    panic("failed to create descriptor pool");
  };

  // desc setup

  VkDescriptorSetAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .descriptorPool = mDescPool,
      .descriptorSetCount = 1,
      .pSetLayouts = mDescLayouts.data(),
  };

  VkDescriptorSet *descSets =
      (VkDescriptorSet *)malloc(1 * sizeof(VkDescriptorSet *));
  if (vkAllocateDescriptorSets(device, &allocInfo, descSets) != VK_SUCCESS) {
    throw std::runtime_error("failed to allocate descriptor sets!");
  }

  mDescSets.push_back(descSets[0]);

  VkDescriptorImageInfo imgInfo{
      .sampler = mSampler,
      .imageView = mImageView,
      .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

  VkWriteDescriptorSet descWrite{
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .dstSet = mDescSets.at(0),
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .pImageInfo = &imgInfo,
  };
  vkUpdateDescriptorSets(device, 1, &descWrite, 0, nullptr);
}