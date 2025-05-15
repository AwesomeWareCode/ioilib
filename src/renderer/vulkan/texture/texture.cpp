#include "texture.hpp"
#include "../command_pool/command_pool.hpp"
#include "../memory/memory.hpp"
#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

Texture *VulkanRenderer::load_texture(std::string fileName) {
  return this->load_texture_from_image(Image::from_file(fileName));
};

Texture *VulkanRenderer::load_texture_from_image(Image image) {
  auto device = setup()->logical_device();
  auto physDevice = setup()->physical_device();

  auto extents = image.extents();
  VulkanTexture *tex = new VulkanTexture(std::shared_ptr<VulkanRenderer>(this),
                                         Rectangle(0, 0, extents.a, extents.b));
  tex->mFilter = TextureFilter::Point;
  tex->mWrap = TextureWrap::Repeat;

  // auto channels = extents.a;
  // VkFormat format = (VkFormat)image.format();

  // std::vector<uint8_t> imageData = image.as_slice();
  // VkDeviceSize imageSize = image.width() * image.height() * 4;

  // tex->mBuffer =
  //     this->create_buffer(imageSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
  //                         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
  //                             VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  // tex->mBuffer->update(device, imageData.data(), imageSize);

  // VkImageCreateInfo imgInfo = {
  //     .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
  //     .imageType = VK_IMAGE_TYPE_2D,
  //     .format = format,
  //     .extent =
  //         (VkExtent3D){
  //             .width = (uint32_t)extents.b,
  //             .height = (uint32_t)extents.c,
  //             .depth = 1,
  //         },
  //     .mipLevels = 1,
  //     .arrayLayers = 1,
  //     .samples = VK_SAMPLE_COUNT_1_BIT,
  //     .tiling = VK_IMAGE_TILING_OPTIMAL,
  //     .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
  //     .sharingMode = VK_SHARING_MODE_EXCLUSIVE,

  //     // ignored because sharing mode isn't set to concurrent.
  //     .queueFamilyIndexCount = 0,
  //     .pQueueFamilyIndices = nullptr,

  //     .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  // };

  // if (vkCreateImage(device, &imgInfo, &gAllocator, &tex->mImage) !=
  //     VK_SUCCESS) {
  //   panic("image creation failed\n");
  // }

  // // assign memory to said buffer.
  // VkMemoryRequirements memRequirements;
  // vkGetImageMemoryRequirements(device, tex->mImage, &memRequirements);
  // uint32_t memTypeIndex = find_mem_type(memRequirements.memoryTypeBits,
  //                                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

  // VkMemoryAllocateInfo allocInfo{
  //     .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
  //     .allocationSize = memRequirements.size,
  //     .memoryTypeIndex = memTypeIndex,
  // };

  // if (vkAllocateMemory(device, &allocInfo, &gAllocator, &tex->mMemory) !=
  //     VK_SUCCESS) {
  //   panic("failed to allocate vertex buffer memory");
  // }

  // if (vkBindImageMemory(device, tex->mImage, tex->mMemory, 0) != VK_SUCCESS)
  // {
  //   panic("failed to bind memory for image\n");
  // }

  return tex;
};

void VulkanRenderer::draw_texture(Texture *texture, Rectangle source,
                                  Rectangle dest, Vec2 origin, float rotation,
                                  Color tint) {
  // VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);

  // VkImageBlit blitRegion{};

  // auto destImage = mSwapchain->images_mut()->at(mImageIndex);

  // blitRegion.srcOffsets[0].x = source.width + source.x;
  // blitRegion.srcOffsets[0].y = source.height + source.y;
  // blitRegion.srcOffsets[0].z = 0;

  // blitRegion.srcOffsets[1].x = source.x;
  // blitRegion.srcOffsets[1].y = source.y;
  // blitRegion.srcOffsets[1].z = 1;

  // blitRegion.dstOffsets[0].x = dest.width + dest.x;
  // blitRegion.dstOffsets[0].y = dest.height + dest.y;
  // blitRegion.dstOffsets[0].z = 0;

  // blitRegion.dstOffsets[1].x = dest.x;
  // blitRegion.dstOffsets[1].y = dest.y;
  // blitRegion.dstOffsets[1].z = 1;

  // blitRegion.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
  // blitRegion.srcSubresource.baseArrayLayer = 0;
  // blitRegion.srcSubresource.layerCount = 1;
  // blitRegion.srcSubresource.mipLevel = 0;

  // blitRegion.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
  // blitRegion.dstSubresource.baseArrayLayer = 0;
  // blitRegion.dstSubresource.layerCount = 1;
  // blitRegion.dstSubresource.mipLevel = 0;

  // mCommandPool->transition_image(vtexture->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
  //                                VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  // mCommandPool->blit_image(
  //     vtexture->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, destImage,
  //     VK_IMAGE_LAYOUT_GENERAL, 1, &blitRegion, (VkFilter)vtexture->mFilter);
};

void VulkanRenderer::update_texture(Texture *texture, std::vector<uint8_t>) {
  println("update_texture");
};

int VulkanTexture::width() { return mGeometry.width; };
int VulkanTexture::height() { return mGeometry.height; };
int VulkanTexture::x() { return mGeometry.x; }
int VulkanTexture::y() { return mGeometry.y; }
PixelFormat VulkanTexture::format() { return mFormat; };
void VulkanTexture::set_filter(TextureFilter filter) { mFilter = filter; };
void VulkanTexture::set_wrap(TextureWrap wrap) { mWrap = wrap; };

void VulkanTexture::move(Vec2 v) {
  mGeometry.x = v.x;
  mGeometry.y = v.y;
}

VulkanTexture::~VulkanTexture() {
  // vkFreeMemory(mRenderer->setup()->logical_device(), mMemory, &gAllocator);
}