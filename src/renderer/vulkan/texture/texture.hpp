#include "../setup/vsetup.hpp"
#include "../shader/buffer/vertex.hpp"
#include "../vulkan.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vk_enum_string_helper.h>
#include <vulkan/vulkan_core.h>

#pragma once

class VulkanTexture : public Texture {
private:
  VulkanRenderer *mRenderer;

  VkImage mImage = nullptr;
  VkImageView mImageView = nullptr;

  VkFramebuffer mFramebuffers[MAX_FRAMES_IN_FLIGHT];

  VmaAllocation mAllocation = nullptr;
  VkSampler mSampler = nullptr;

  Shader *mShader = nullptr;

  PixelFormat mFormat = PixelFormat::R8G8B8A8_SRGB;
  TextureFilter mFilter = TextureFilter::Linear;
  TextureWrap mWrap = TextureWrap::Repeat;

  std::vector<VkDescriptorSetLayout> mDescLayouts;
  VkDescriptorPool mDescPool = nullptr;
  std::vector<VkDescriptorSet> mDescSets;

  // cached shit for draw_quad
  VertexBuffer *mBuffer = nullptr;
  std::vector<Vertex> mSavedVertices;

  Vec2 mGeometry;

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

  friend class Swapchain;

  friend class VulkanRenderer;
  friend class VulkanShader;

public:
  int width() override;
  int height() override;

  PixelFormat format() override;
  void set_filter(TextureFilter filter) override;
  void set_wrap(TextureWrap wrap) override;
  ~VulkanTexture();

  void set_shader(Shader *shader) override;

  // void load_shader(std::vector<uint32_t> vertBuffer,
  //                  std::vector<uint32_t> fragBuffer) override;
};

class Swapchain {
  // Swapchains use a reference instead of a shared_ptr because it needs to use
  // a reference when creating VulkanTextures.
  VulkanRenderer *mRenderer;

  VkSurfaceFormatKHR mFormat;
  VkPresentModeKHR mMode;
  VkExtent2D mSwapExtent;
  VkSwapchainKHR mSwapchain;
  VulkanTexture *mImages[MAX_FRAMES_IN_FLIGHT] = {};

protected:
  Swapchain(VulkanRenderer *renderer) : mRenderer(renderer) {};

public:
  static Swapchain *create(VulkanRenderer *);
  ~Swapchain();

  VkFormat format() { return mFormat.format; };
  VkColorSpaceKHR color_space() { return mFormat.colorSpace; }
  VkPresentModeKHR mode() { return mMode; }
  VkExtent2D extent() { return mSwapExtent; }
  VkSwapchainKHR swapchain() { return mSwapchain; }

  VulkanTexture **images() { return mImages; }

  // The below functions are for functionality that would normally be in if/else
  // statements in the swapchain creation functions.
  // Basically, once these have run once, we replace a function pointer with
  // another function that gives the cached result, thereby reducing any future
  // if/else statements.
  static VkSwapchainCreateInfoKHR
  create_info_func_init(Swapchain *th, uint32_t width, uint32_t height);
  static VkSwapchainCreateInfoKHR
  create_info_func_get(Swapchain *r, uint32_t width, uint32_t height);

  static VkSurfaceFormatKHR
  format_func_init(VSetup::SwapchainCapabilities *capabilities);
  static VkSurfaceFormatKHR
  format_func_get(VSetup::SwapchainCapabilities *capabilities);
};
