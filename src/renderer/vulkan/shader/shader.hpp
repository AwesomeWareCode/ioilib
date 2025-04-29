#ifndef VULKAN_SHADER
#define VULKAN_SHADER

#include <ioilib/types.hpp>
#include <vulkan/vulkan_core.h>
class VulkanShader : public Shader {
  VkShaderModule mShaderModule;

public:
  VulkanShader();
};

#endif