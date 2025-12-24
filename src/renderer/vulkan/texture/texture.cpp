#include "texture.hpp"
#include "../api/vkcmd.hpp"
#include "../command_pool/command_pool.hpp"
#include "../setup/vsetup.hpp"
#include "../shader/shader.hpp"
#include "../vulkan.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <array>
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

  auto tex = internal_load_texture_blank(
      imWidth, imHeight, imWidth * imHeight * 4 * sizeof(uint8_t),
      VK_FORMAT_R8G8B8A8_SRGB);

  update_texture(tex, imageData);

  tex->set_shader(default_shader());

  return tex;
};

void VulkanTexture::set_shader(Shader *shader) {
  VulkanRenderer *v = reinterpret_cast<VulkanRenderer *>(mRenderer);
  auto device = v->setup()->logical_device();
  auto vshader = reinterpret_cast<VulkanShader *>(shader);

  mShader = vshader;

  if (mDescPool != nullptr) {
    vkDestroyDescriptorPool(device, mDescPool, nullptr);
    mDescPool = nullptr;
  }
  if (mDescLayout != nullptr) {
    vkDestroyDescriptorSetLayout(device, mDescLayout, nullptr);
  }
  desc_setup(v);
}

Texture *VulkanRenderer::internal_load_texture_blank(uint32_t width,
                                                     uint32_t height,
                                                     uint32_t length,
                                                     VkFormat format) {

  VkImageCreateInfo imgInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
      .imageType = VK_IMAGE_TYPE_2D,
      .format = format,
      .extent = VkExtent3D({
          .width = width,   // These are set when the load_texture_blank
                            // function actually activates.
          .height = height, // These are set when the load_texture_blank
                            // function actually activates.
          .depth = 1,
      }),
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

  VmaAllocationCreateInfo allocInfo{
      .flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT,
      .usage = VMA_MEMORY_USAGE_AUTO,
      .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
      .priority = 0.5f,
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

  if (this->mFullySetup) {
    tex->set_shader(default_shader());
  }

  if (mInCommandBuffer) {
    command_pool()->transition_image_vtex(
        tex, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
  }

  return tex;
};

Texture *VulkanRenderer::load_texture_blank(uint32_t width, uint32_t height) {
  int imageSize = width * height * 4 * sizeof(uint8_t);

  return internal_load_texture_blank(width, height, imageSize,
                                     mSwapchain->format());
}

Texture *VulkanRenderer::load_texture_blank_ex(uint32_t width, uint32_t height,
                                               uint32_t length,
                                               TextureFormat format) {
  VkFormat f;
  switch (format) {
  case TextureFormat::Undefined:
    f = VK_FORMAT_UNDEFINED;
    break;
  case TextureFormat::R8G8B8A8_UNORM:
    f = VK_FORMAT_R8G8B8A8_UNORM;
    break;
  case TextureFormat::R8G8B8A8_SNORM:
    f = VK_FORMAT_R8G8B8A8_SNORM;
    break;
  case TextureFormat::R8G8B8A8_UINT:
    f = VK_FORMAT_R8G8B8A8_UINT;
    break;
  case TextureFormat::R8G8B8A8_SINT:
    f = VK_FORMAT_R8G8B8A8_SINT;
    break;
  case TextureFormat::A8B8G8R8_UNORM_PACK32:
    f = VK_FORMAT_A8B8G8R8_UNORM_PACK32;
    break;
  case TextureFormat::A8B8G8R8_SNORM_PACK32:
    f = VK_FORMAT_A8B8G8R8_SNORM_PACK32;
    break;
  case TextureFormat::A8B8G8R8_UINT_PACK32:
    f = VK_FORMAT_A8B8G8R8_UINT_PACK32;
    break;
  case TextureFormat::A8B8G8R8_SINT_PACK32:
    f = VK_FORMAT_A8B8G8R8_SINT_PACK32;
    break;
  case TextureFormat::R16G16B16A16_UINT:
    f = VK_FORMAT_R16G16B16A16_UINT;
    break;
  case TextureFormat::R16G16B16A16_SINT:
    f = VK_FORMAT_R16G16B16A16_SINT;
    break;
  case TextureFormat::R16G16B16A16_SFLOAT:
    f = VK_FORMAT_R16G16B16A16_SFLOAT;
    break;
  case TextureFormat::R32_UINT:
    f = VK_FORMAT_R32_UINT;
    break;
  case TextureFormat::R32_SINT:
    f = VK_FORMAT_R32_SINT;
    break;
  case TextureFormat::R32_SFLOAT:
    f = VK_FORMAT_R32_SFLOAT;
    break;
  case TextureFormat::R32G32_UINT:
    f = VK_FORMAT_R32G32_UINT;
    break;
  case TextureFormat::R32G32_SINT:
    f = VK_FORMAT_R32G32_SINT;
    break;
  case TextureFormat::R32G32_SFLOAT:
    f = VK_FORMAT_R32G32_SFLOAT;
    break;
  case TextureFormat::R32G32B32A32_UINT:
    f = VK_FORMAT_R32G32B32A32_UINT;
    break;
  case TextureFormat::R32G32B32A32_SINT:
    f = VK_FORMAT_R32G32B32A32_SINT;
    break;
  case TextureFormat::R32G32B32A32_SFLOAT:
    f = VK_FORMAT_R32G32B32A32_SFLOAT;
    break;
  case TextureFormat::R8G8B8A8_SRGB:
    f = VK_FORMAT_R8G8B8A8_SRGB;
    break;
  };

  return internal_load_texture_blank(width, height, length, f);
}

VulkanTexture::VulkanTexture(VulkanRenderer *renderer, VkImage img,
                             Vec2 geometry, VkFormat format)
    : mGeometry(geometry), mRenderer(renderer), mImage(img) {
  auto setup = renderer->setup();
  auto device = setup->logical_device();
  auto physDevice = setup->physical_device();

  mFormat = format;

  // get the max Anisotropy (+ whether the gpu supports it)
  vkGetPhysicalDeviceProperties(physDevice, &mProps);
  vkGetPhysicalDeviceFeatures(physDevice, &mSupportedFeatures);

  // Create the texture's sampler
  mFilter = TextureFilter::Linear;
  mWrap = TextureWrap::Clamp;

  // mVertices = {
  //     Vertex(Vec3(0, 0, 0), Vec3(1.0f, 0.0f, 0.0f), Vec2(0.0f, 0.0f)),
  //     Vertex(Vec3(0, 0, 0), Vec3(0.0f, 1.0f, 0.0f), Vec2(1.0f, 0.0f)),
  //     Vertex(Vec3(0, 0, 0), Vec3(0.0f, 0.0f, 1.0f), Vec2(1.0f, 1.0f)),
  //     Vertex(Vec3(0, 0, 0), Vec3(1.0f, 1.0f, 1.0f), Vec2(0.0f, 1.0f)),
  // };

  this->view_setup(renderer);
  this->sampler_setup(renderer);

  int imageSize = geometry.x * geometry.y * 4 * sizeof(uint8_t);
}

void VulkanTexture::view_setup(VulkanRenderer *renderer) {
  auto device = renderer->setup()->logical_device();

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

void VulkanTexture::sampler_setup(VulkanRenderer *renderer) {
  auto device = renderer->setup()->logical_device();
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
  samplerInfo.anisotropyEnable = (filter == VK_FILTER_NEAREST)
                                     ? false
                                     : mSupportedFeatures.samplerAnisotropy;
  samplerInfo.maxAnisotropy =
      (filter == VK_FILTER_NEAREST) ? 0 : mProps.limits.maxSamplerAnisotropy;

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

void VulkanTexture::sampler_destroy(VulkanRenderer *renderer) {
  auto device = renderer->setup()->logical_device();
};

void VulkanTexture::destroy(VulkanRenderer *renderer) {
  auto device = renderer->setup()->logical_device();

  vkDeviceWaitIdle(device);

  vkDestroySampler(device, mSampler, nullptr);

  vkDestroyImageView(device, mImageView, nullptr);
  vmaDestroyImage(renderer->allocator(), mImage, mAllocation);

  if (mDescPool != nullptr) {
    vkDestroyDescriptorPool(device, mDescPool, nullptr);
    mDescPool = nullptr;
  }
  if (mDescLayout != nullptr) {
    vkDestroyDescriptorSetLayout(device, mDescLayout, nullptr);
  }

  delete mVertexBuffer;
}

void VulkanTexture::resize(VulkanRenderer *renderer, int width, int height) {
  auto device = renderer->setup()->logical_device();

  this->destroy(renderer);

  mImageCreateInfo.extent.width = width;
  mImageCreateInfo.extent.height = height;
  mGeometry.x = width;
  mGeometry.y = height;
  VK_CMD(vmaCreateImage(renderer->allocator(), &mImageCreateInfo,
                        &mAllocCreateInfo, &mImage, &mAllocation, nullptr));
  this->view_setup(renderer);
  this->sampler_setup(renderer);
}

void VulkanRenderer::update_texture(Texture *texture,
                                    std::vector<uint8_t> imageData) {
  VulkanTexture *vtexture = reinterpret_cast<VulkanTexture *>(texture);
  void *data;

  if (vtexture->mBuffer != nullptr) {
    delete vtexture->mBuffer;
  }
  vtexture->mBuffer =
      create_buffer(imageData.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  VK_CMD(vmaMapMemory(mAllocator, vtexture->mBuffer->mAllocation, &data));
  std::memcpy(data, imageData.data(), imageData.size());
  vmaUnmapMemory(mAllocator, vtexture->mBuffer->mAllocation);

  mCommands.push_back(
      VRC::update_texture_cmd(mSelTex, VRCT::UpdateTexture(vtexture)));
};

int VulkanTexture::width() { return mGeometry.x; };
int VulkanTexture::height() { return mGeometry.y; };
void VulkanTexture::set_filter(TextureFilter filter) {
  mFilter = filter;
  sampler_destroy(mRenderer);
  sampler_setup(mRenderer);
  if (this->mShader) {
    set_shader(this->mShader);
  }
};
void VulkanTexture::set_wrap(TextureWrap wrap) {
  mWrap = wrap;
  sampler_destroy(mRenderer);
  sampler_setup(mRenderer);
  if (this->mShader) {
    set_shader(this->mShader);
  }
};

VulkanTexture::~VulkanTexture() { this->destroy(mRenderer); }

void VulkanTexture::copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) {
  mRenderer->mTextureCopyCommands.push_back(TextureCopyCommand{
      .srcTexture = this,
      .destTexture = dstImage,
      .source = source,
      .dest = dest,
  });
}

void VulkanTexture::draw_blit(VulkanRenderer *renderer,
                              Renderer::TextureOptions opts,
                              VulkanTexture *dstImage) {
  auto source = opts.source;
  auto dest = opts.dest;

  auto vdimage = reinterpret_cast<VulkanTexture *>(dstImage);

  auto command_pool = renderer->command_pool();

  command_pool->transition_image_vtex(this,
                                      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  command_pool->transition_image_vtex(vdimage,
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

  vkCmdBlitImage(command_pool->buffer(), mImage,
                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, vdimage->mImage,
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blitRegion,
                 VK_FILTER_NEAREST);

  command_pool->untransition_image_vtex(this);
  command_pool->untransition_image_vtex(vdimage);
};
// For some reason we need an array that starts with NULL, this tells Vulkan
// that we have no offsets.
static VkDeviceSize offsets[] = {0};

void VulkanTexture::push_quads(VulkanRenderer *renderer,
                               Renderer::TextureOptions opts,
                               VulkanTexture *dstImage) {
  auto source = opts.source;
  auto dest = opts.dest;
  auto tint = opts.tint;
  auto origin = opts.origin;

  auto image_index = renderer->image_index();

  auto srcWidth = width();
  auto srcHeight = height();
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

  auto ox = (origin.x / dstWidth);
  auto oy = (origin.y / dstHeight);

  std::array<Vertex, 4> verts = {
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(sx, sy)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(sx + sw, sy)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(sx + sw, sy + sh)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(sx, sy + sh)),
  };

  verts[0].mTexCoord.x = sx;
  verts[0].mTexCoord.y = sy;
  verts[1].mTexCoord.x = sx + sw;
  verts[1].mTexCoord.y = sy;
  verts[2].mTexCoord.x = sx + sw;
  verts[2].mTexCoord.y = sy + sh;
  verts[3].mTexCoord.x = sx;
  verts[3].mTexCoord.y = sy + sh;

  Vec3 pos[4] = {
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
  };

  if (opts.rotation == 0) {
    pos[0].x = (float)(dx - ox);
    pos[0].y = (float)(dy - oy);
    pos[1].x = (float)((dx + dw) - ox);
    pos[1].y = (float)(dy - oy);
    pos[3].x = (float)(dx - ox);
    pos[3].y = (float)((dy + dh) - oy);
    pos[2].x = (float)((dx + dw) - ox);
    pos[2].y = (float)((dy + dh) - oy);
  } else {
    float sinRotation = sinf(opts.rotation);
    float cosRotation = cosf(opts.rotation);

    pos[0].x = dx + -ox * cosRotation - -oy * sinRotation;
    pos[0].y = dy + -ox * sinRotation + -oy * cosRotation;

    pos[1].x = dx + (-ox + dw) * cosRotation - -oy * sinRotation;
    pos[1].y = dy + (-ox + dw) * sinRotation + -oy * cosRotation;

    pos[2].x = dx + (-ox + dw) * cosRotation - (-oy + dh) * sinRotation;
    pos[2].y = dy + (-ox + dw) * sinRotation + (-oy + dh) * cosRotation;

    pos[3].x = dx + -ox * cosRotation - (-oy + dh) * sinRotation;
    pos[3].y = dy + -ox * sinRotation + (-oy + dh) * cosRotation;
  }

  if (opts.flippedX && !opts.flippedY) {
    verts[0].mPos = pos[1];
    verts[1].mPos = pos[0];
    verts[2].mPos = pos[3];
    verts[3].mPos = pos[2];
  } else if (!opts.flippedX && opts.flippedY) {
    verts[0].mPos = pos[3];
    verts[1].mPos = pos[2];
    verts[2].mPos = pos[1];
    verts[3].mPos = pos[0];
  } else if (opts.flippedX && opts.flippedY) {
    verts[0].mPos = pos[2];
    verts[1].mPos = pos[3];
    verts[2].mPos = pos[0];
    verts[3].mPos = pos[1];
  } else {
    verts[0].mPos = pos[0];
    verts[1].mPos = pos[1];
    verts[2].mPos = pos[2];
    verts[3].mPos = pos[3];
  }

  // color
  for (int i = 0; i < 4; i++) {
    verts[i].mColor.r = (tint.r / 255.0);
    verts[i].mColor.g = (tint.g / 255.0);
    verts[i].mColor.b = (tint.b / 255.0);
    verts[i].mColor.a = (tint.a / 255.0);
  }

  std::list<uint16_t> indices = {
      uint16_t(mVertIndex + 0), //
      uint16_t(mVertIndex + 1), //
      uint16_t(mVertIndex + 2), //
      uint16_t(mVertIndex + 2), //
      uint16_t(mVertIndex + 3), //
      uint16_t(mVertIndex + 0), //
  };

  mIndices.insert(mIndices.end(), indices.begin(), indices.end());
  mVertices.insert(mVertices.end(), verts.begin(), verts.end());
  mVertIndex += verts.size();
}

void VulkanTexture::draw_quads(VulkanRenderer *renderer) {
  auto command_pool = renderer->command_pool();
  auto vshader = reinterpret_cast<VulkanShader *>(mShader);

  if (vshader != nullptr) {
    vshader->mUniformBuffer->update();
  }

  // if (mBufferIndex < mVertexBuffers.size()) {
  if (mVertices.size() == 0) {
    return;
  }

  if (mVertexBuffer == nullptr) {
    mVertexBuffer = new VertexBuffer(renderer);
  }
  mVertexBuffer->set_vertices(mVertices.data(), mVertices.size());
  mVertexBuffer->set_indices(mIndices.data(), mIndices.size());

  vkCmdBindVertexBuffers(command_pool->buffer(), 0, 1,
                         &mVertexBuffer->vertexBuffer->buffer, offsets);
  vkCmdBindIndexBuffer(command_pool->buffer(),
                       mVertexBuffer->indexBuffer->buffer, 0,
                       VK_INDEX_TYPE_UINT16);

  vkCmdBindDescriptorSets(
      command_pool->buffer(), VK_PIPELINE_BIND_POINT_GRAPHICS,
      vshader->mPipelineLayout, 0, 1, &mDescSet, 0, nullptr);

  command_pool->untransition_image_vtex(this);
  vkCmdDrawIndexed(command_pool->buffer(), mIndices.size(), 1, 0, 0, 0);

  //   ++mBufferIndex;
  // } else {
  //   println("refusing to draw texture a {}nth time! investigate!",
  //           mBufferIndex);
  // }
}
void VulkanTexture::reset_quads() {
  mVertices.erase(mVertices.begin(), mVertices.end());
  mIndices.erase(mIndices.begin(), mIndices.end());
  mVertIndex = 0;
  mBufferIndex = 0;
}

void VulkanTexture::desc_setup(VulkanRenderer *renderer) {
  auto device = renderer->setup()->logical_device();

  std::vector<VkDescriptorSetLayoutBinding> layoutBinding = {
      VkDescriptorSetLayoutBinding{
          .binding = 0,
          .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
          .descriptorCount = 1,
          .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
          .pImmutableSamplers = nullptr,
      },

  };

  if (mShader != nullptr) {
    layoutBinding.push_back(VkDescriptorSetLayoutBinding{
        .binding = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
        .pImmutableSamplers = nullptr,
    });
    for (auto extra : mShader->mExtraBindings) {
      layoutBinding.push_back(extra.layout);
    }
  };

  VkDescriptorSetLayoutCreateInfo descLayoutInfo{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
      .bindingCount = (uint32_t)layoutBinding.size(),
      .pBindings = layoutBinding.data(),
  };

  VK_CMD(vkCreateDescriptorSetLayout(device, &descLayoutInfo, nullptr,
                                     &this->mDescLayout));

  std::vector<VkDescriptorPoolSize> poolSizes = {(VkDescriptorPoolSize){
      .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .descriptorCount = 1,
  }};

  if (mShader != NULL) {
    poolSizes.push_back((VkDescriptorPoolSize){
        .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount = 1,
    });
    for (auto extra : mShader->mExtraBindings) {
      poolSizes.push_back(extra.pool_size);
    }
  };

  VkDescriptorPoolCreateInfo poolCreate{
      .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
      .maxSets = 1,
      .poolSizeCount = (uint32_t)poolSizes.size(),
      .pPoolSizes = poolSizes.data(),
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

  std::vector<VkWriteDescriptorSet> descWrite = {VkWriteDescriptorSet{
      .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
      .dstSet = mDescSet,
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
      .pImageInfo = &imgInfo,
  }};

  if (mShader != NULL) {
    auto uniformBuf = mShader->uniform_buffer();

    VkDescriptorBufferInfo bufInfo{
        .buffer = uniformBuf->buffer(),
        .offset = 0,
        .range = uniformBuf->size(),
    };
    descWrite.push_back(VkWriteDescriptorSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = mDescSet,
        .dstBinding = 1,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .pBufferInfo = &bufInfo,
    });
    for (auto extra : mShader->mExtraBindings) {
      extra.writeSet.dstSet = mDescSet;
      descWrite.push_back(extra.writeSet);
    }
  }
  vkUpdateDescriptorSets(device, descWrite.size(), descWrite.data(), 0,
                         nullptr);
}

Image VulkanTexture::to_image() {
  auto width = this->width();
  auto height = this->height();
  std::vector<uint8_t> data;
  data.resize(width * height * 4);

  mBuffer->map_memory(data.data(), data.size());

  return Image::from_raw(width, height, data);
}
