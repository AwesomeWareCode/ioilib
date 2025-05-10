#include "command_pool/command_pool.hpp"
#include "imageview/imageview.hpp"
#include "ioilib/types.hpp"
#include "setup/vsetup.hpp"
#include "shader/shader.hpp"
#include "swapchain/swapchain.hpp"
#include "vertex/vertex.hpp"
#include "vulkan.hpp"
#include <cassert>
#include <fstream>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

std::vector<uint32_t> load_file(std::string filename) {
  // open the file. With cursor at the end
  std::ifstream file(filename, std::ios::ate | std::ios::binary);

  if (!file.is_open()) {
    println("ERROR: {} not found\n", filename.c_str());
    exit(0);
  }

  // find what the size of the file is by looking up the location of the cursor
  // because the cursor is at the end, it gives the size directly in bytes
  size_t fileSize = (size_t)file.tellg();

  // spirv expects the buffer to be on uint32, so make sure to reserve a int
  // vector big enough for the entire file
  std::vector<uint32_t> buffer(fileSize / sizeof(uint32_t));

  // put file cursor at beginning
  file.seekg(0);

  // load the entire file into the buffer
  file.read((char *)buffer.data(), fileSize);

  // now that the file is loaded into the buffer, we can close it
  file.close();

  return buffer;
}

VulkanRenderer::VulkanRenderer(WindowWithVulkan *win) { this->mWindow = win; }

void VulkanRenderer::init() {
  std::shared_ptr<VulkanRenderer> th = std::shared_ptr<VulkanRenderer>(this);

  this->mSetup = VSetup::create(th);

  this->mSwapchain = Swapchain::create(th);

  this->mImageViews = std::vector<ImageView *>();
  auto swapImages = this->mSwapchain->images_mut();
  auto format = this->mSwapchain->format();
  for (size_t i = 0; i < swapImages->size(); i++) {
    auto img = ImageView::create(th, &swapImages->at(i), format);
    this->mImageViews.push_back(img);
  }

  this->mShader = this->load_shader(load_file("../shaders/triangle.vert.spv"),
                                    load_file("../shaders/triangle.frag.spv"));
  VulkanShader *vshader = reinterpret_cast<VulkanShader *>(this->mShader);
  VkExtent2D extent = this->mSwapchain->extent();

  this->mFramebuffers.resize(swapImages->size());

  auto device = this->setup()->logical_device();

  // Create the framebuffers
  for (size_t i = 0; i < this->mImageViews.size(); i++) {
    if (this->mImageViews.at(i) == nullptr) {
      continue;
    }
    VkImageView attachments[] = {**this->mImageViews.at(i)};

    VkFramebufferCreateInfo framebufferInfo{
        .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
        .renderPass = vshader->mRenderPass->inner(),
        .attachmentCount = 1,
        .pAttachments = attachments,
        .width = extent.width,
        .height = extent.height,
        .layers = 1,
    };

    if (vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                            &mFramebuffers[i]) != VK_SUCCESS) {
      panic("failed to create framebuffer!");
    }
  }

  this->mCommandPool = CommandPool::create(th);

  VkSemaphoreCreateInfo semaphoreInfo{
      .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
  };

  VkFenceCreateInfo fenceInfo{
      .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
      .flags = VK_FENCE_CREATE_SIGNALED_BIT,
  };

  if (vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                        &mImageAvaliableSemaphore) != VK_SUCCESS ||
      vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                        &mRenderFinishedSemaphore) != VK_SUCCESS ||
      vkCreateFence(device, &fenceInfo, nullptr, &mInFlightFence) !=
          VK_SUCCESS) {
    panic("failed to create semaphores!");
  }

  mVertices = {
      Vertex(Vec2(0.0f, -0.5f), Vec3(1.0f, 0.0f, 0.0f)),
      Vertex(Vec2(0.5f, 0.5f), Vec3(0.0f, 1.0f, 0.0f)),
      Vertex(Vec2(-0.5f, 0.5f), Vec3(0.0f, 0.0f, 1.0f)),
  };
  mVertexBuffer = new VertexBuffer(th, mVertices);
}

VulkanRenderer::~VulkanRenderer() {

  auto device = this->setup()->logical_device();

  vkDestroySemaphore(device, mImageAvaliableSemaphore, nullptr);
  vkDestroySemaphore(device, mRenderFinishedSemaphore, nullptr);
  vkDestroyFence(device, mInFlightFence, nullptr);
}
