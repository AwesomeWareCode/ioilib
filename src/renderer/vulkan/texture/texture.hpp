#include "../setup/vsetup.hpp"
#include "../shader/buffer/vertex.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>

#pragma once

class VulkanTexture : public Texture {
private:
  VulkanRenderer *mRenderer;

  VkFramebuffer mAltFramebuffer;

  VkSampler mSampler = nullptr;

  Shader *mShader = nullptr;

  VkFormat mFormat;
  VkPhysicalDeviceFeatures mSupportedFeatures;
  VkPhysicalDeviceProperties mProps;

  VkImageCreateInfo mImageCreateInfo;
  VmaAllocationCreateInfo mAllocCreateInfo;

  VkImage mImage = nullptr;
  VkImageView mImageView = nullptr;
  TextureFilter mFilter = TextureFilter::Linear;
  TextureWrap mWrap = TextureWrap::Repeat;
  VmaAllocation mAllocation = nullptr;

  VkDescriptorSetLayout mDescLayout = nullptr;
  VkDescriptorPool mDescPool = nullptr;
  VkDescriptorSet mDescSet = nullptr;

  std::array<VertexBuffer *, 16384> mBuffers;
  int mBufferIndex = 0;
  std::vector<Vertex> mVertices;

  Vec2 mGeometry;

  bool mReady = false;

  VulkanTexture(VulkanRenderer *renderer, VkImage img, Vec2 geometry, VkFormat);

  static void draw_blip(VulkanTexture *self, VulkanTexture *dstImage,
                        Rectangle source, Rectangle dest, Vec2 origin,
                        float rotation, Color tint);
  static void draw_quad(VulkanTexture *self, VulkanTexture *dstImage,
                        Rectangle source, Rectangle dest, Vec2 origin,
                        float rotation, Color tint);

  void (*mDrawFunc)(VulkanTexture *self, VulkanTexture *dstImage,
                    Rectangle source, Rectangle dest, Vec2 origin,
                    float rotation, Color tint) = draw_blip;

  void desc_setup();
  void destroy();
  void view_setup();
  void sampler_setup();
  void sampler_destroy();
  void resize(int width, int height);

  int width_quad_friendly();

  friend class Swapchain;

  friend class VulkanRenderer;
  friend class VulkanShader;

public:
  int width() override;
  int height() override;

  // PixelFormat format() override;
  void set_filter(TextureFilter filter) override;
  void set_wrap(TextureWrap wrap) override;
  ~VulkanTexture() override;

  void set_shader(Shader *shader) override;
  void copy_texture(Texture *dstImage, Vec2 source, Vec2 dest) override;
};

class Swapchain {
  // Swapchains use a reference instead of a shared_ptr because it needs to use
  // a reference when creating VulkanTextures.
  VulkanRenderer *mRenderer;

  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain;
  VkImage *mTempImages = nullptr;
  VulkanTexture *mImages[MAX_FRAMES_IN_FLIGHT] = {};
  VkSwapchainCreateInfoKHR mCreateInfo;

protected:
  Swapchain(VulkanRenderer *renderer) : mRenderer(renderer) {};

public:
  static Swapchain *create(VulkanRenderer *);

  void setup();
  void create();
  void destroy();
  void recreate();

  ~Swapchain();

  VkFormat format() { return mFormat.format; };
  VkColorSpaceKHR color_space() { return mFormat.colorSpace; }
  VkPresentModeKHR mode() { return mMode; }
  VkExtent2D extent() { return mSwapExtent; }
  VkSwapchainKHR swapchain() { return mSwapchain; }

  VulkanTexture **images() { return mImages; }
};
