#include "../setup/vsetup.hpp"
#include "../vulkan.hpp"
#include <vulkan/vulkan_core.h>

#ifndef IMAGEVIEW_HPP
#define IMAGEVIEW_HPP

class ImageView : public HasVulkanRenderer {
  VkImageView mView = nullptr;

protected:
  ImageView() {};

public:
  static ImageView *create(std::shared_ptr<VulkanRenderer> r, VkImage *,
                           VkFormat);
  ~ImageView();

  VkImageView operator*() { return this->mView; }
};

#endif