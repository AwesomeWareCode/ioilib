#include "texture.hpp"
#include "../command_pool/command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "../shader/shader.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

const auto now = std::chrono::system_clock::now();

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
      .tiling = VK_IMAGE_TILING_LINEAR,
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

  VK_CMD(vmaCreateImage(mAllocator, &imgInfo, &allocInfo, &vk_img, &alloc,
                        nullptr));

  VulkanTexture *tex = new VulkanTexture(this, vk_img, Vec2(imWidth, imHeight),
                                         VK_FORMAT_R8G8B8A8_SRGB);

  tex->mAllocation = alloc;
  tex->mImageCreateInfo = imgInfo;
  tex->mAllocCreateInfo = allocInfo;

  update_texture(tex, imageData);

  mLoadedTextures.push_back(tex);

  // If this image is loaded after the command pool exists, take the
  // opprutunity to define its image layout.
  if (mCommandPool != nullptr) {
    // mCommandPool->begin_command_buffer(&COMMON_COMMAND_BUFFER_BEGIN_INFO,
    //                                    mImageIndex);
    // mCommandPool->transition_image(tex->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
    //                                VK_IMAGE_LAYOUT_GENERAL);
    // mCommandPool->end_command_buffer();
    tex->mReady = true;
  }

  return tex;
};

void VulkanTexture::set_shader(Shader *shader) {
  auto device = mRenderer->setup()->logical_device();
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

  this->mDrawFunc = draw_quad;
  mShader = shader;

  for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
  }

  if (mDescPool != nullptr) {
    vkDestroyDescriptorPool(device, mDescPool, nullptr);
    mDescPool = nullptr;
  }
  if (mDescLayout != nullptr) {
    vkDestroyDescriptorSetLayout(device, mDescLayout, nullptr);
  }
  desc_setup();
}

Texture *VulkanRenderer::internal_load_texture_blank(uint32_t width,
                                                     uint32_t height,
                                                     uint32_t length,
                                                     VkFormat format) {

  VkImageCreateInfo imgInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = format,
      .extent =
          (VkExtent3D){
              .width = width,   // These are set when the load_texture_blank
                                // function actually activates.
              .height = height, // These are set when the load_texture_blank
                                // function actually activates.
              .depth = 1,
          },
      .mipLevels = 1,
      .arrayLayers = 1,
      .samples = VK_SAMPLE_COUNT_1_BIT,
      .tiling = VK_IMAGE_TILING_LINEAR,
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

  VK_CMD(vmaCreateImage(mAllocator, &imgInfo, &allocInfo, &vk_img, &alloc,
                        nullptr));

  assert(alloc);

  VulkanTexture *tex =
      new VulkanTexture(this, vk_img, Vec2(width, height), format);
  tex->mAllocation = alloc;
  tex->mImageCreateInfo = imgInfo;
  tex->mAllocCreateInfo = allocInfo;

  uint8_t *imageData = (uint8_t *)malloc(length);
  memset(imageData, 0, length);
  update_texture(tex, std::vector<uint8_t>(imageData, imageData + length));
  free(imageData);

  mLoadedTextures.push_back(tex);

  return tex;
};

static VkFormat format_translation[] = {
    [(uint8_t)TextureFormat::Undefined] = VK_FORMAT_UNDEFINED,
    [(uint8_t)TextureFormat::R4G4_UNORM_PACK8] = VK_FORMAT_R4G4_UNORM_PACK8,
    [(uint8_t)TextureFormat::R4G4B4A4_UNORM_PACK16] =
        VK_FORMAT_R4G4B4A4_UNORM_PACK16,
    [(uint8_t)TextureFormat::B4G4R4A4_UNORM_PACK16] =
        VK_FORMAT_B4G4R4A4_UNORM_PACK16,
    [(uint8_t)TextureFormat::R5G6B5_UNORM_PACK16] =
        VK_FORMAT_R5G6B5_UNORM_PACK16,
    [(uint8_t)TextureFormat::B5G6R5_UNORM_PACK16] =
        VK_FORMAT_B5G6R5_UNORM_PACK16,
    [(uint8_t)TextureFormat::R5G5B5A1_UNORM_PACK16] =
        VK_FORMAT_R5G5B5A1_UNORM_PACK16,
    [(uint8_t)TextureFormat::B5G5R5A1_UNORM_PACK16] =
        VK_FORMAT_B5G5R5A1_UNORM_PACK16,
    [(uint8_t)TextureFormat::A1R5G5B5_UNORM_PACK16] =
        VK_FORMAT_A1R5G5B5_UNORM_PACK16,
    [(uint8_t)TextureFormat::R8_UNORM] = VK_FORMAT_R8_UNORM,
    [(uint8_t)TextureFormat::R8_SNORM] = VK_FORMAT_R8_SNORM,
    [(uint8_t)TextureFormat::R8_USCALED] = VK_FORMAT_R8_USCALED,
    [(uint8_t)TextureFormat::R8_SSCALED] = VK_FORMAT_R8_SSCALED,
    [(uint8_t)TextureFormat::R8_UINT] = VK_FORMAT_R8_UINT,
    [(uint8_t)TextureFormat::R8_SINT] = VK_FORMAT_R8_SINT,
    [(uint8_t)TextureFormat::R8_SRGB] = VK_FORMAT_R8_SRGB,
    [(uint8_t)TextureFormat::R8G8_UNORM] = VK_FORMAT_R8G8_UNORM,
    [(uint8_t)TextureFormat::R8G8_SNORM] = VK_FORMAT_R8G8_SNORM,
    [(uint8_t)TextureFormat::R8G8_USCALED] = VK_FORMAT_R8G8_USCALED,
    [(uint8_t)TextureFormat::R8G8_SSCALED] = VK_FORMAT_R8G8_SSCALED,
    [(uint8_t)TextureFormat::R8G8_UINT] = VK_FORMAT_R8G8_UINT,
    [(uint8_t)TextureFormat::R8G8_SINT] = VK_FORMAT_R8G8_SINT,
    [(uint8_t)TextureFormat::R8G8_SRGB] = VK_FORMAT_R8G8_SRGB,
    [(uint8_t)TextureFormat::R8G8B8_UNORM] = VK_FORMAT_R8G8B8_UNORM,
    [(uint8_t)TextureFormat::R8G8B8_SNORM] = VK_FORMAT_R8G8B8_SNORM,
    [(uint8_t)TextureFormat::R8G8B8_USCALED] = VK_FORMAT_R8G8B8_USCALED,
    [(uint8_t)TextureFormat::R8G8B8_SSCALED] = VK_FORMAT_R8G8B8_SSCALED,
    [(uint8_t)TextureFormat::R8G8B8_UINT] = VK_FORMAT_R8G8B8_UINT,
    [(uint8_t)TextureFormat::R8G8B8_SINT] = VK_FORMAT_R8G8B8_SINT,
    [(uint8_t)TextureFormat::R8G8B8_SRGB] = VK_FORMAT_R8G8B8_SRGB,
    [(uint8_t)TextureFormat::B8G8R8_UNORM] = VK_FORMAT_B8G8R8_UNORM,
    [(uint8_t)TextureFormat::B8G8R8_SNORM] = VK_FORMAT_B8G8R8_SNORM,
    [(uint8_t)TextureFormat::B8G8R8_USCALED] = VK_FORMAT_B8G8R8_USCALED,
    [(uint8_t)TextureFormat::B8G8R8_SSCALED] = VK_FORMAT_B8G8R8_SSCALED,
    [(uint8_t)TextureFormat::B8G8R8_UINT] = VK_FORMAT_B8G8R8_UINT,
    [(uint8_t)TextureFormat::B8G8R8_SINT] = VK_FORMAT_B8G8R8_SINT,
    [(uint8_t)TextureFormat::B8G8R8_SRGB] = VK_FORMAT_B8G8R8_SRGB,
    [(uint8_t)TextureFormat::R8G8B8A8_UNORM] = VK_FORMAT_R8G8B8A8_UNORM,
    [(uint8_t)TextureFormat::R8G8B8A8_SNORM] = VK_FORMAT_R8G8B8A8_SNORM,
    [(uint8_t)TextureFormat::R8G8B8A8_USCALED] = VK_FORMAT_R8G8B8A8_USCALED,
    [(uint8_t)TextureFormat::R8G8B8A8_SSCALED] = VK_FORMAT_R8G8B8A8_SSCALED,
    [(uint8_t)TextureFormat::R8G8B8A8_UINT] = VK_FORMAT_R8G8B8A8_UINT,
    [(uint8_t)TextureFormat::R8G8B8A8_SINT] = VK_FORMAT_R8G8B8A8_SINT,
    [(uint8_t)TextureFormat::R8G8B8A8_SRGB] = VK_FORMAT_R8G8B8A8_SRGB,
    [(uint8_t)TextureFormat::B8G8R8A8_UNORM] = VK_FORMAT_B8G8R8A8_UNORM,
    [(uint8_t)TextureFormat::B8G8R8A8_SNORM] = VK_FORMAT_B8G8R8A8_SNORM,
    [(uint8_t)TextureFormat::B8G8R8A8_USCALED] = VK_FORMAT_B8G8R8A8_USCALED,
    [(uint8_t)TextureFormat::B8G8R8A8_SSCALED] = VK_FORMAT_B8G8R8A8_SSCALED,
    [(uint8_t)TextureFormat::B8G8R8A8_UINT] = VK_FORMAT_B8G8R8A8_UINT,
    [(uint8_t)TextureFormat::B8G8R8A8_SINT] = VK_FORMAT_B8G8R8A8_SINT,
    [(uint8_t)TextureFormat::B8G8R8A8_SRGB] = VK_FORMAT_B8G8R8A8_SRGB,
    [(uint8_t)TextureFormat::A8B8G8R8_UNORM_PACK32] =
        VK_FORMAT_A8B8G8R8_UNORM_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_SNORM_PACK32] =
        VK_FORMAT_A8B8G8R8_SNORM_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_USCALED_PACK32] =
        VK_FORMAT_A8B8G8R8_USCALED_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_SSCALED_PACK32] =
        VK_FORMAT_A8B8G8R8_SSCALED_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_UINT_PACK32] =
        VK_FORMAT_A8B8G8R8_UINT_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_SINT_PACK32] =
        VK_FORMAT_A8B8G8R8_SINT_PACK32,
    [(uint8_t)TextureFormat::A8B8G8R8_SRGB_PACK32] =
        VK_FORMAT_A8B8G8R8_SRGB_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_UNORM_PACK32] =
        VK_FORMAT_A2R10G10B10_UNORM_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_SNORM_PACK32] =
        VK_FORMAT_A2R10G10B10_SNORM_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_USCALED_PACK32] =
        VK_FORMAT_A2R10G10B10_USCALED_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_SSCALED_PACK32] =
        VK_FORMAT_A2R10G10B10_SSCALED_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_UINT_PACK32] =
        VK_FORMAT_A2R10G10B10_UINT_PACK32,
    [(uint8_t)TextureFormat::A2R10G10B10_SINT_PACK32] =
        VK_FORMAT_A2R10G10B10_SINT_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_UNORM_PACK32] =
        VK_FORMAT_A2B10G10R10_UNORM_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_SNORM_PACK32] =
        VK_FORMAT_A2B10G10R10_SNORM_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_USCALED_PACK32] =
        VK_FORMAT_A2B10G10R10_USCALED_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_SSCALED_PACK32] =
        VK_FORMAT_A2B10G10R10_SSCALED_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_UINT_PACK32] =
        VK_FORMAT_A2B10G10R10_UINT_PACK32,
    [(uint8_t)TextureFormat::A2B10G10R10_SINT_PACK32] =
        VK_FORMAT_A2B10G10R10_SINT_PACK32,
    [(uint8_t)TextureFormat::R16_UNORM] = VK_FORMAT_R16_UNORM,
    [(uint8_t)TextureFormat::R16_SNORM] = VK_FORMAT_R16_SNORM,
    [(uint8_t)TextureFormat::R16_USCALED] = VK_FORMAT_R16_USCALED,
    [(uint8_t)TextureFormat::R16_SSCALED] = VK_FORMAT_R16_SSCALED,
    [(uint8_t)TextureFormat::R16_UINT] = VK_FORMAT_R16_UINT,
    [(uint8_t)TextureFormat::R16_SINT] = VK_FORMAT_R16_SINT,
    [(uint8_t)TextureFormat::R16_SFLOAT] = VK_FORMAT_R16_SFLOAT,
    [(uint8_t)TextureFormat::R16G16_UNORM] = VK_FORMAT_R16G16_UNORM,
    [(uint8_t)TextureFormat::R16G16_SNORM] = VK_FORMAT_R16G16_SNORM,
    [(uint8_t)TextureFormat::R16G16_USCALED] = VK_FORMAT_R16G16_USCALED,
    [(uint8_t)TextureFormat::R16G16_SSCALED] = VK_FORMAT_R16G16_SSCALED,
    [(uint8_t)TextureFormat::R16G16_UINT] = VK_FORMAT_R16G16_UINT,
    [(uint8_t)TextureFormat::R16G16_SINT] = VK_FORMAT_R16G16_SINT,
    [(uint8_t)TextureFormat::R16G16_SFLOAT] = VK_FORMAT_R16G16_SFLOAT,
    [(uint8_t)TextureFormat::R16G16B16_UNORM] = VK_FORMAT_R16G16B16_UNORM,
    [(uint8_t)TextureFormat::R16G16B16_SNORM] = VK_FORMAT_R16G16B16_SNORM,
    [(uint8_t)TextureFormat::R16G16B16_USCALED] = VK_FORMAT_R16G16B16_USCALED,
    [(uint8_t)TextureFormat::R16G16B16_SSCALED] = VK_FORMAT_R16G16B16_SSCALED,
    [(uint8_t)TextureFormat::R16G16B16_UINT] = VK_FORMAT_R16G16B16_UINT,
    [(uint8_t)TextureFormat::R16G16B16_SINT] = VK_FORMAT_R16G16B16_SINT,
    [(uint8_t)TextureFormat::R16G16B16_SFLOAT] = VK_FORMAT_R16G16B16_SFLOAT,
    [(uint8_t)TextureFormat::R16G16B16A16_UNORM] = VK_FORMAT_R16G16B16A16_UNORM,
    [(uint8_t)TextureFormat::R16G16B16A16_SNORM] = VK_FORMAT_R16G16B16A16_SNORM,
    [(uint8_t)TextureFormat::R16G16B16A16_USCALED] =
        VK_FORMAT_R16G16B16A16_USCALED,
    [(uint8_t)TextureFormat::R16G16B16A16_SSCALED] =
        VK_FORMAT_R16G16B16A16_SSCALED,
    [(uint8_t)TextureFormat::R16G16B16A16_UINT] = VK_FORMAT_R16G16B16A16_UINT,
    [(uint8_t)TextureFormat::R16G16B16A16_SINT] = VK_FORMAT_R16G16B16A16_SINT,
    [(uint8_t)TextureFormat::R16G16B16A16_SFLOAT] =
        VK_FORMAT_R16G16B16A16_SFLOAT,
    [(uint8_t)TextureFormat::R32_UINT] = VK_FORMAT_R32_UINT,
    [(uint8_t)TextureFormat::R32_SINT] = VK_FORMAT_R32_SINT,
    [(uint8_t)TextureFormat::R32_SFLOAT] = VK_FORMAT_R32_SFLOAT,
    [(uint8_t)TextureFormat::R32G32_UINT] = VK_FORMAT_R32G32_UINT,
    [(uint8_t)TextureFormat::R32G32_SINT] = VK_FORMAT_R32G32_SINT,
    [(uint8_t)TextureFormat::R32G32_SFLOAT] = VK_FORMAT_R32G32_SFLOAT,
    [(uint8_t)TextureFormat::R32G32B32_UINT] = VK_FORMAT_R32G32B32_UINT,
    [(uint8_t)TextureFormat::R32G32B32_SINT] = VK_FORMAT_R32G32B32_SINT,
    [(uint8_t)TextureFormat::R32G32B32_SFLOAT] = VK_FORMAT_R32G32B32_SFLOAT,
    [(uint8_t)TextureFormat::R32G32B32A32_UINT] = VK_FORMAT_R32G32B32A32_UINT,
    [(uint8_t)TextureFormat::R32G32B32A32_SINT] = VK_FORMAT_R32G32B32A32_SINT,
    [(uint8_t)TextureFormat::R32G32B32A32_SFLOAT] =
        VK_FORMAT_R32G32B32A32_SFLOAT,
    [(uint8_t)TextureFormat::R64_UINT] = VK_FORMAT_R64_UINT,
    [(uint8_t)TextureFormat::R64_SINT] = VK_FORMAT_R64_SINT,
    [(uint8_t)TextureFormat::R64_SFLOAT] = VK_FORMAT_R64_SFLOAT,
    [(uint8_t)TextureFormat::R64G64_UINT] = VK_FORMAT_R64G64_UINT,
    [(uint8_t)TextureFormat::R64G64_SINT] = VK_FORMAT_R64G64_SINT,
    [(uint8_t)TextureFormat::R64G64_SFLOAT] = VK_FORMAT_R64G64_SFLOAT,
    [(uint8_t)TextureFormat::R64G64B64_UINT] = VK_FORMAT_R64G64B64_UINT,
    [(uint8_t)TextureFormat::R64G64B64_SINT] = VK_FORMAT_R64G64B64_SINT,
    [(uint8_t)TextureFormat::R64G64B64_SFLOAT] = VK_FORMAT_R64G64B64_SFLOAT,
    [(uint8_t)TextureFormat::R64G64B64A64_UINT] = VK_FORMAT_R64G64B64A64_UINT,
    [(uint8_t)TextureFormat::R64G64B64A64_SINT] = VK_FORMAT_R64G64B64A64_SINT,
    [(uint8_t)TextureFormat::R64G64B64A64_SFLOAT] =
        VK_FORMAT_R64G64B64A64_SFLOAT,
    [(uint8_t)TextureFormat::B10G11R11_UFLOAT_PACK32] =
        VK_FORMAT_B10G11R11_UFLOAT_PACK32,
    [(uint8_t)TextureFormat::E5B9G9R9_UFLOAT_PACK32] =
        VK_FORMAT_E5B9G9R9_UFLOAT_PACK32,
    [(uint8_t)TextureFormat::D16_UNORM] = VK_FORMAT_D16_UNORM,
    [(uint8_t)TextureFormat::X8_D24_UNORM_PACK32] =
        VK_FORMAT_X8_D24_UNORM_PACK32,
    [(uint8_t)TextureFormat::D32_SFLOAT] = VK_FORMAT_D32_SFLOAT,
    [(uint8_t)TextureFormat::S8_UINT] = VK_FORMAT_S8_UINT,
    [(uint8_t)TextureFormat::D16_UNORM_S8_UINT] = VK_FORMAT_D16_UNORM_S8_UINT,
    [(uint8_t)TextureFormat::D24_UNORM_S8_UINT] = VK_FORMAT_D24_UNORM_S8_UINT,
    [(uint8_t)TextureFormat::D32_SFLOAT_S8_UINT] = VK_FORMAT_D32_SFLOAT_S8_UINT,
    [(uint8_t)TextureFormat::BC1_RGB_UNORM_BLOCK] =
        VK_FORMAT_BC1_RGB_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC1_RGB_SRGB_BLOCK] = VK_FORMAT_BC1_RGB_SRGB_BLOCK,
    [(uint8_t)TextureFormat::BC1_RGBA_UNORM_BLOCK] =
        VK_FORMAT_BC1_RGBA_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC1_RGBA_SRGB_BLOCK] =
        VK_FORMAT_BC1_RGBA_SRGB_BLOCK,
    [(uint8_t)TextureFormat::BC2_UNORM_BLOCK] = VK_FORMAT_BC2_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC2_SRGB_BLOCK] = VK_FORMAT_BC2_SRGB_BLOCK,
    [(uint8_t)TextureFormat::BC3_UNORM_BLOCK] = VK_FORMAT_BC3_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC3_SRGB_BLOCK] = VK_FORMAT_BC3_SRGB_BLOCK,
    [(uint8_t)TextureFormat::BC4_UNORM_BLOCK] = VK_FORMAT_BC4_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC4_SNORM_BLOCK] = VK_FORMAT_BC4_SNORM_BLOCK,
    [(uint8_t)TextureFormat::BC5_UNORM_BLOCK] = VK_FORMAT_BC5_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC5_SNORM_BLOCK] = VK_FORMAT_BC5_SNORM_BLOCK,
    [(uint8_t)TextureFormat::BC6H_UFLOAT_BLOCK] = VK_FORMAT_BC6H_UFLOAT_BLOCK,
    [(uint8_t)TextureFormat::BC6H_SFLOAT_BLOCK] = VK_FORMAT_BC6H_SFLOAT_BLOCK,
    [(uint8_t)TextureFormat::BC7_UNORM_BLOCK] = VK_FORMAT_BC7_UNORM_BLOCK,
    [(uint8_t)TextureFormat::BC7_SRGB_BLOCK] = VK_FORMAT_BC7_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8_UNORM_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8_SRGB_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8A1_UNORM_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8A1_SRGB_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8A8_UNORM_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ETC2_R8G8B8A8_SRGB_BLOCK] =
        VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK,
    [(uint8_t)TextureFormat::EAC_R11_UNORM_BLOCK] =
        VK_FORMAT_EAC_R11_UNORM_BLOCK,
    [(uint8_t)TextureFormat::EAC_R11_SNORM_BLOCK] =
        VK_FORMAT_EAC_R11_SNORM_BLOCK,
    [(uint8_t)TextureFormat::EAC_R11G11_UNORM_BLOCK] =
        VK_FORMAT_EAC_R11G11_UNORM_BLOCK,
    [(uint8_t)TextureFormat::EAC_R11G11_SNORM_BLOCK] =
        VK_FORMAT_EAC_R11G11_SNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_4x4_UNORM_BLOCK] =
        VK_FORMAT_ASTC_4x4_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_4x4_SRGB_BLOCK] =
        VK_FORMAT_ASTC_4x4_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_5x4_UNORM_BLOCK] =
        VK_FORMAT_ASTC_5x4_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_5x4_SRGB_BLOCK] =
        VK_FORMAT_ASTC_5x4_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_5x5_UNORM_BLOCK] =
        VK_FORMAT_ASTC_5x5_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_5x5_SRGB_BLOCK] =
        VK_FORMAT_ASTC_5x5_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_6x5_UNORM_BLOCK] =
        VK_FORMAT_ASTC_6x5_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_6x5_SRGB_BLOCK] =
        VK_FORMAT_ASTC_6x5_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_6x6_UNORM_BLOCK] =
        VK_FORMAT_ASTC_6x6_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_6x6_SRGB_BLOCK] =
        VK_FORMAT_ASTC_6x6_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x5_UNORM_BLOCK] =
        VK_FORMAT_ASTC_8x5_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x5_SRGB_BLOCK] =
        VK_FORMAT_ASTC_8x5_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x6_UNORM_BLOCK] =
        VK_FORMAT_ASTC_8x6_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x6_SRGB_BLOCK] =
        VK_FORMAT_ASTC_8x6_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x8_UNORM_BLOCK] =
        VK_FORMAT_ASTC_8x8_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_8x8_SRGB_BLOCK] =
        VK_FORMAT_ASTC_8x8_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x5_UNORM_BLOCK] =
        VK_FORMAT_ASTC_10x5_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x5_SRGB_BLOCK] =
        VK_FORMAT_ASTC_10x5_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x6_UNORM_BLOCK] =
        VK_FORMAT_ASTC_10x6_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x6_SRGB_BLOCK] =
        VK_FORMAT_ASTC_10x6_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x8_UNORM_BLOCK] =
        VK_FORMAT_ASTC_10x8_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x8_SRGB_BLOCK] =
        VK_FORMAT_ASTC_10x8_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x10_UNORM_BLOCK] =
        VK_FORMAT_ASTC_10x10_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_10x10_SRGB_BLOCK] =
        VK_FORMAT_ASTC_10x10_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_12x10_UNORM_BLOCK] =
        VK_FORMAT_ASTC_12x10_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_12x10_SRGB_BLOCK] =
        VK_FORMAT_ASTC_12x10_SRGB_BLOCK,
    [(uint8_t)TextureFormat::ASTC_12x12_UNORM_BLOCK] =
        VK_FORMAT_ASTC_12x12_UNORM_BLOCK,
    [(uint8_t)TextureFormat::ASTC_12x12_SRGB_BLOCK] =
        VK_FORMAT_ASTC_12x12_SRGB_BLOCK,
};

Texture *VulkanRenderer::load_texture_blank(uint32_t width, uint32_t height) {
  int imageSize = width * height * 4 * sizeof(uint8_t);

  return internal_load_texture_blank(width, height, imageSize,
                                     mSwapchain->format());
}

Texture *VulkanRenderer::load_texture_blank_ex(uint32_t width, uint32_t height,
                                               uint32_t length,
                                               TextureFormat format) {
  return internal_load_texture_blank(width, height, length,
                                     format_translation[(uint8_t)format]);
}

VulkanTexture::VulkanTexture(VulkanRenderer *renderer, VkImage img,
                             Vec2 geometry, VkFormat format)
    : mGeometry(geometry), mRenderer(renderer), mImage(img) {
  auto setup = mRenderer->setup();
  auto device = setup->logical_device();
  auto physDevice = setup->physical_device();

  mFormat = format;

  // get the max Anisotropy (+ whether the gpu supports it)
  vkGetPhysicalDeviceProperties(physDevice, &mProps);
  vkGetPhysicalDeviceFeatures(physDevice, &mSupportedFeatures);

  // Create the texture's sampler
  mFilter = TextureFilter::Linear;
  mWrap = TextureWrap::Clamp;

  mVertices = {
      Vertex(Vec2(0, 0), Vec3(1.0f, 0.0f, 0.0f), Vec2(0.0f, 0.0f)),
      Vertex(Vec2(0, 0), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 0.0f)),
      Vertex(Vec2(0, 0), Vec3(0.0f, 0.0f, 1.0f), Vec2(1.0f, 1.0f)),
      Vertex(Vec2(0, 0), Vec3(1.0f, 1.0f, 1.0f), Vec2(0.0f, 1.0f)),
  };

  this->view_setup();
  this->sampler_setup();

  memset(mBuffers.data(), 0, sizeof(size_t) * mBuffers.size());
}

void VulkanTexture::view_setup() {
  auto device = mRenderer->setup()->logical_device();

  VkImageViewCreateInfo viewCreateInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .image = mImage,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = mFormat,
      .components = {},
      .subresourceRange =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .baseMipLevel = 0,
              .levelCount = 1,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
  };

  VK_CMD(vkCreateImageView(device, &viewCreateInfo, nullptr, &mImageView));
}

void VulkanTexture::sampler_setup() {
  auto device = mRenderer->setup()->logical_device();
  VkFilter filter;
  VkSamplerAddressMode addressMode;

  switch (mFilter) {
  case TextureFilter::Point:
    filter = VK_FILTER_NEAREST;
    break;
  case TextureFilter::Linear:
    filter = VK_FILTER_LINEAR;
    break;
  }

  switch (mWrap) {
  case TextureWrap::Repeat:
    addressMode = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    break;
  case TextureWrap::Clamp:
    addressMode = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    break;
  case TextureWrap::MirrorRepeat:
    addressMode = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    break;
  case TextureWrap::MirrorClamp:
    addressMode = VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
    break;
  }

  // Vulkan's designator layout for VkSamplerCreateInfo in particular is stupid
  // but gcc based compilers (thanks MinGW) don't like when we mix it up. So
  // fuck it we just initialize it like this.
  VkSamplerCreateInfo samplerInfo{};

  samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
  samplerInfo.magFilter = filter;
  samplerInfo.minFilter = filter;

  samplerInfo.addressModeU = addressMode;
  samplerInfo.addressModeV = addressMode;
  samplerInfo.addressModeW = addressMode;

  // we wanna enable anistropy based on whether the gpu supports it.
  // ...which it most likely does. but we can technically live with out it
  // so fuck it we'll allow it to be optional.
  samplerInfo.anisotropyEnable = mSupportedFeatures.samplerAnisotropy;
  samplerInfo.maxAnisotropy = mProps.limits.maxSamplerAnisotropy;

  samplerInfo.borderColor = VK_BORDER_COLOR_INT_TRANSPARENT_BLACK;

  // false if we want 0..1 for texture coordinates; true if we want
  // 0..texSize.
  samplerInfo.unnormalizedCoordinates = VK_FALSE;

  // we do not care about shadow maps
  samplerInfo.compareEnable = VK_FALSE;

  // we do not care about mipmapping
  samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
  samplerInfo.mipLodBias = 0.0f;
  samplerInfo.minLod = 0.0f;
  samplerInfo.maxLod = 0.0f;

  VK_CMD(vkCreateSampler(device, &samplerInfo, nullptr, &mSampler));
}

void VulkanTexture::destroy() {
  auto device = mRenderer->setup()->logical_device();

  // vkDestroyPipeline(device, mPipeline, nullptr);
  // vkDestroyPipelineLayout(device, mPipelineLayout, nullptr);

  vmaDestroyImage(mRenderer->allocator(), mImage, mAllocation);
  vkDestroySampler(device, mSampler, nullptr);
  vkDestroyImageView(device, mImageView, nullptr);
}

void VulkanTexture::resize(int width, int height) {
  auto device = mRenderer->setup()->logical_device();

  this->destroy();

  mImageCreateInfo.extent.width = width;
  mImageCreateInfo.extent.height = height;
  mGeometry.x = width;
  mGeometry.y = height;
  VK_CMD(vmaCreateImage(mRenderer->allocator(), &mImageCreateInfo,
                        &mAllocCreateInfo, &mImage, &mAllocation, nullptr));
  this->view_setup();
  this->sampler_setup();
}

void VulkanRenderer::update_texture(Texture *texture,
                                    std::vector<uint8_t> imageData) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);
  void *data;

  VK_CMD(vmaMapMemory(mAllocator, vtexture->mAllocation, &data));
  memcpy(data, imageData.data(), imageData.size());
  vmaUnmapMemory(mAllocator, vtexture->mAllocation);
};

int VulkanTexture::width() { return mGeometry.x; };
int VulkanTexture::height() { return mGeometry.y; };
// PixelFormat VulkanTexture::format() { return *(PixelFormat *)&mFormat; };
void VulkanTexture::set_filter(TextureFilter filter) { mFilter = filter; };
void VulkanTexture::set_wrap(TextureWrap wrap) { mWrap = wrap; };

VulkanTexture::~VulkanTexture() { this->destroy(); }

void VulkanTexture::copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) {
  VkImageCopy blitRegion = {
      .srcSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .srcOffset = (VkOffset3D){(int)source.x, (int)source.y, 0},
      .dstSubresource =
          {
              .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
              .mipLevel = 0,
              .baseArrayLayer = 0,
              .layerCount = 1,
          },
      .dstOffset = (VkOffset3D){(int)dest.x, (int)dest.y, 0},
      .extent =
          (VkExtent3D){(uint32_t)this->width(), (uint32_t)this->height(), 1}};

  auto command_pool = this->mRenderer->command_pool();
  command_pool->copy_image(this->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           reinterpret_cast<VulkanTexture *>(dstImage)->mImage,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
                           &blitRegion);
}

void VulkanTexture::draw_blip(VulkanTexture *self, VulkanTexture *dstImage,
                              Rectangle source, Rectangle dest, Vec2 origin,
                              float rotation, Color tint) {
  auto vdimage = reinterpret_cast<VulkanTexture *>(dstImage);

  auto command_pool = self->mRenderer->command_pool();

  command_pool->transition_image(self->mImage, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);

  command_pool->transition_image(vdimage->mImage, VK_IMAGE_LAYOUT_GENERAL,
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
      self->mImage, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, vdimage->mImage,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion, VK_FILTER_NEAREST);

  command_pool->transition_image(self->mImage,
                                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                 VK_IMAGE_LAYOUT_GENERAL);

  command_pool->transition_image(vdimage->mImage,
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

  auto srcWidth = self->width();
  auto srcHeight = self->height();
  auto dstWidth = dstImage->width() / 2.0;
  auto dstHeight = dstImage->height() / 2.0;

  auto sx = (source.x / srcWidth);
  auto sy = (source.y / srcHeight);
  auto sw = (source.width / srcWidth);
  auto sh = (source.height / srcHeight);

  auto dx = (dest.x / dstWidth) - 1.0f;
  auto dy = (dest.y / dstHeight) - 1.0f;
  auto dw = (dest.width / dstWidth);
  auto dh = (dest.height / dstHeight);

  self->mVertices[0].mTexCoord.x = sx;
  self->mVertices[0].mTexCoord.y = sy;
  self->mVertices[1].mTexCoord.x = sx + sw;
  self->mVertices[1].mTexCoord.y = sy;
  self->mVertices[2].mTexCoord.x = sx + sw;
  self->mVertices[2].mTexCoord.y = sy + sh;
  self->mVertices[3].mTexCoord.x = sx;
  self->mVertices[3].mTexCoord.y = sy + sh;

  self->mVertices[0].mPos.x = dx;
  self->mVertices[0].mPos.y = dy;
  self->mVertices[1].mPos.x = dx + dw;
  self->mVertices[1].mPos.y = dy;
  self->mVertices[2].mPos.x = dx + dw;
  self->mVertices[2].mPos.y = dy + dh;
  self->mVertices[3].mPos.x = dx;
  self->mVertices[3].mPos.y = dy + dh;

  // color
  for (int i = 0; i < 4; i++) {
    self->mVertices[i].mColor.x = (tint.r / 255.0);
    self->mVertices[i].mColor.y = (tint.g / 255.0);
    self->mVertices[i].mColor.z = (tint.b / 255.0);
  }

  if (self->mBufferIndex < self->mBuffers.size()) {
    auto buffer = self->mBuffers.at(self->mBufferIndex);
    //   println("{}: {}", self->mBufferIndex, buffer == nullptr ? "true" :
    //   "false");
    if (buffer == nullptr) {
      buffer = new VertexBuffer(self->mRenderer, self->mVertices);
    } else {
      buffer->set_vertices(self->mVertices);
    }
    self->mBuffers.at(self->mBufferIndex) = buffer;

    VkBuffer vertexBuffers[] = {buffer->vertex_buffer()->inner()};
    VkDeviceSize offsets[] = {0};
    VkBuffer indexBuffer = buffer->indice_buffer()->inner();

    command_pool->bind_vertex_buffers(0, 1, vertexBuffers, offsets);
    command_pool->bind_index_buffer(indexBuffer, 0, VK_INDEX_TYPE_UINT16);

    command_pool->bind_descriptor_sets(VK_PIPELINE_BIND_POINT_GRAPHICS,
                                       vshader->mPipelineLayout, 0, 1,
                                       &self->mDescSet, 0, nullptr);

    command_pool->draw_indexed(6, 1, 0, 0, 0);

    self->mBufferIndex++;
  } else {
    println("refusing to draw texture a {}nth time! investigate!",
            self->mBufferIndex);
  }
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

  VK_CMD(vkCreateDescriptorSetLayout(device, &descLayoutInfo, nullptr,
                                     &this->mDescLayout));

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

  VK_CMD(vkCreateDescriptorPool(device, &poolCreate, nullptr, &mDescPool));

  // desc setup

  VkDescriptorSetAllocateInfo allocInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
      .descriptorPool = mDescPool,
      .descriptorSetCount = 1,
      .pSetLayouts = &mDescLayout,
  };

  VK_CMD(vkAllocateDescriptorSets(device, &allocInfo, &mDescSet));

  VkDescriptorImageInfo imgInfo{
      .sampler = mSampler,
      .imageView = mImageView,
      .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
  };

  VkWriteDescriptorSet descWrite{
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .dstSet = mDescSet,
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .pImageInfo = &imgInfo,
  };
  vkUpdateDescriptorSets(device, 1, &descWrite, 0, nullptr);
}