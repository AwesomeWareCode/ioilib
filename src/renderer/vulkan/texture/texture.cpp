#include "texture.hpp"
#include "../command_pool/command_pool.hpp"
#include "../memory/memory.hpp"
#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

const auto now = std::chrono::system_clock::now();

Texture *VulkanRenderer::load_texture(std::string fileName) {
  return this->load_texture_from_image(Image::from_file(fileName));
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
      .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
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

  return tex;
};

// semi-constant info for load_texture_blank.
VkImageCreateInfo gLoadTextureBlank_ImgInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = VK_FORMAT_R8G8B8A8_SRGB,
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
    .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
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

// In debug builds, we wanna ensure this function succeeds, but in release
// builds, we wanna skip the if statement.
#define VMA_TEXTURE_CALL                                                       \
  vmaCreateImage(mAllocator, &gLoadTextureBlank_ImgInfo, \ 
                     &gLoadTextureBlank_AllocInfo,                             \
                 &vk_img, &alloc, nullptr)

#ifdef IOILIB_DEBUG
  if (VMA_TEXTURE_CALL != VK_SUCCESS) {
    panic("failed to create blank texture!");
  };
#else
  VMA_TEXTURE_CALL;
#endif

#undef VMA_TEXTURE_CALL

  VulkanTexture *tex = new VulkanTexture(this, vk_img, Vec2(width, height),
                                         VK_FORMAT_R8G8B8A8_SRGB);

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
  if (vkCreateImageView(device, &viewCreateInfo, &gAllocator, &mImageView) !=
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

  if (vkCreateSampler(device, &samplerInfo, &gAllocator, &mSampler) !=
      VK_SUCCESS) {
    panic("failed to create sampler");
  }
}

void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);
  auto destImage = reinterpret_cast<VulkanTexture *>(mSelTex)->mImage;

  mCommandPool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  mCommandPool->transition_image(destImage, VK_IMAGE_LAYOUT_GENERAL,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  VkImageBlit blitRegion{};

  blitRegion.srcOffsets[0].x = source.width + source.x;
  blitRegion.srcOffsets[0].y = source.height + source.y;
  blitRegion.srcOffsets[0].z = 0;

  blitRegion.srcOffsets[1].x = source.x;
  blitRegion.srcOffsets[1].y = source.y;
  blitRegion.srcOffsets[1].z = 1;

  blitRegion.dstOffsets[0].x = dest.width + dest.x;
  blitRegion.dstOffsets[0].y = dest.height + dest.y;
  blitRegion.dstOffsets[0].z = 0;

  blitRegion.dstOffsets[1].x = dest.x;
  blitRegion.dstOffsets[1].y = dest.y;
  blitRegion.dstOffsets[1].z = 1;

  blitRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
  blitRegion.srcSubresource.baseArrayLayer = 0;
  blitRegion.srcSubresource.layerCount = 1;
  blitRegion.srcSubresource.mipLevel = 0;

  blitRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
  blitRegion.dstSubresource.baseArrayLayer = 0;
  blitRegion.dstSubresource.layerCount = 1;
  blitRegion.dstSubresource.mipLevel = 0;

  mCommandPool->blit_image(
      vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, destImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);

  mCommandPool->transition_image(vtexture->mImage,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                 VK_IMAGE_LAYOUT_GENERAL);

  mCommandPool->transition_image(
      destImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_GENERAL);
};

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
  vkDestroySampler(device, mSampler, &gAllocator);
  vkDestroyImageView(device, mImageView, &gAllocator);
}