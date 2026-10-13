#include "../shader/buffer/vertex.hpp"
#include "../shader/shader.hpp"
#include "../vulkan.hpp"
#include "../vulkan_functions.h"
#include "ioilib/renderer.hpp"
#include "ioilib/types.hpp"
#include <cstdint>

#pragma once

class VulkanTexture : public Texture {
private:
  VulkanRenderer *mRenderer = nullptr;
  VulkanShader *mShader = nullptr;

  VkFormat mFormat;
  VkPhysicalDeviceFeatures mSupportedFeatures;
  VkPhysicalDeviceProperties mProps;

  std::vector<Vertex> mVerts = {
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
      Vertex(Vec3(0, 0, 0), Color::white(), Vec2(0, 0)),
  };
  Vec3 mPos[4] = {
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
      Vec3(0, 0, 0),
  };

  VkSampler mSampler = VK_NULL_HANDLE;

  VkImageCreateInfo mImageCreateInfo;
  VmaAllocationCreateInfo mAllocCreateInfo;

  VkImage mImage = VK_NULL_HANDLE;
  VkImageView mImageView = VK_NULL_HANDLE;
  TextureFilter mFilter = TextureFilter::Linear;
  TextureWrap mWrap = TextureWrap::Repeat;
  VmaAllocation mAllocation = VK_NULL_HANDLE;

  VkDescriptorSetLayout mDescLayout = VK_NULL_HANDLE;
  VkDescriptorPool mDescPool = VK_NULL_HANDLE;
  // one per frame in flight, each pointing at that frame's uniform buffer.
  VkDescriptorSet mDescSets[MAX_FRAMES_IN_FLIGHT] = {};

  // one per frame in flight: these are host-mapped and rewritten every frame,
  // so a single buffer would be overwritten while older frames still read it.
  VertexBuffer *mVertexBuffers[MAX_FRAMES_IN_FLIGHT] = {};
  int mBufferIndex = 0;
  int mVertIndex = 0;

  std::array<Vertex, MAX_TEXTURE_VERTICES> mVertices;
  std::array<uint16_t, MAX_TEXTURE_VERTICES> mIndices;
  size_t mVertCursor = 0;
  size_t mIndCursor = 0;

  Vec2 mGeometry;

  bool mReady = false;

  Buffer *mBuffer = nullptr;
  bool mNeedsCopy = false;

  VkImageLayout mCurLayout = VK_IMAGE_LAYOUT_GENERAL;
  VkImageLayout mOldLayout = VK_IMAGE_LAYOUT_UNDEFINED;

  VulkanTexture(VulkanRenderer *renderer, VkImage img, Vec2 geometry, VkFormat);

  // Draw using the blit functions

  void desc_setup(VulkanRenderer *renderer);
  void destroy(VulkanRenderer *renderer);
  void view_setup(VulkanRenderer *renderer);
  void sampler_setup(VulkanRenderer *renderer);
  void sampler_destroy(VulkanRenderer *renderer);
  void resize(VulkanRenderer *renderer, int width, int height);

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

  Image to_image() override;

  VkImage image() { return mImage; }

  // Register a new current image layout for the VulkanTexture.
  // This does not actually change it. See CommandPool::transition_image.
  void register_cur_layout(VkImageLayout val) {
    mOldLayout = mCurLayout;
    mCurLayout = val;

    // println("(texture) mOldLayout: {}, mCurLayout {}",
    // string_VkImageLayout(mOldLayout), string_VkImageLayout(mCurLayout));
  }
  // Unregister the current image layout for the VulkanTexture, setting it back
  // to what it was before the current one was registered. This does not
  // actually change it. See CommandPool::transition_image.
  void unregister_cur_layout() { mCurLayout = mOldLayout; }

  // Return the current image layout registered with the texture.
  VkImageLayout cur_layout() { return mCurLayout; }

  // Return the old image layout registered with the texture.
  VkImageLayout old_layout() { return mOldLayout; }

  void draw_blit(VulkanRenderer *renderer, Renderer::TextureOptions opts,
                 VulkanTexture *dstImage);

  void push_quads(VulkanRenderer *renderer, Renderer::TextureOptions opts,
                  VulkanTexture *dstImage);
  void draw_verts(VulkanRenderer *renderer);

  void push_verts(VulkanRenderer *renderer, std::vector<Vertex> verts,
                  std::vector<uint16_t> indices);
  void reset_verts();

  VkImageView image_view() { return mImageView; }
};

class SwapchainImage {
  VkImageLayout mOldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
  VkImageLayout mCurLayout = VK_IMAGE_LAYOUT_UNDEFINED;

public:
  uint32_t index;
  VkImage image;
  VkImageView view;

  inline VkImageView image_view() { return view; }

  // Register a new current image layout for the VulkanTexture.
  // This does not actually change it. See CommandPool::transition_image.
  void register_cur_layout(VkImageLayout val) {
    if (val != mCurLayout) {
      mOldLayout = mCurLayout;
      mCurLayout = val;
    }
  }
  // Unregister the current image layout for the VulkanTexture, setting it back
  // to what it was before the current one was registered. This does not
  // actually change it. See CommandPool::transition_image.
  void unregister_cur_layout() { mCurLayout = mOldLayout; }

  // Return the current image layout registered with the texture.
  VkImageLayout cur_layout() { return mCurLayout; }

  // Return the old image layout registered with the texture.
  VkImageLayout old_layout() { return mOldLayout; }
};

class Swapchain {
  // Swapchains use a reference instead of a shared_ptr because it needs to use
  // a reference when creating VulkanTextures.
  VulkanRenderer *mRenderer;

  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain = VK_NULL_HANDLE;

  SwapchainImage mCurrImage;
  uint32_t mImageCount = 0;

  VkImage mImages[MAX_SWAPCHAIN_IMAGES] = {};
  VkImageView mViews[MAX_SWAPCHAIN_IMAGES] = {};
  VkImageViewCreateInfo mViewCreateInfo;
  VkSwapchainCreateInfoKHR mSwapchainCreateInfo;

protected:
  Swapchain(VulkanRenderer *renderer) : mRenderer(renderer) {};

public:
  static Swapchain *create(VulkanRenderer *);

  void setup();
  void create();
  void destroy();
  void recreate();

  SwapchainImage *acquire(VkSemaphore semaphore);

  ~Swapchain();

  VkFormat format() { return mFormat.format; };
  VkColorSpaceKHR color_space() { return mFormat.colorSpace; }
  VkPresentModeKHR mode() { return mMode; }
  VkExtent2D extent() { return mSwapExtent; }
  VkSwapchainKHR swapchain() { return mSwapchain; }
  uint32_t width() { return mSwapExtent.width; }
  uint32_t height() { return mSwapExtent.height; }
  uint32_t imageCount() { return mImageCount; }
  VkImage *images() { return mImages; }
  VkImageView *views() { return mViews; }
};
