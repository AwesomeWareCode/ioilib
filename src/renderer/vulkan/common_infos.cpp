#include "vulkan.hpp"

VkCommandBufferBeginInfo COMMON_COMMAND_BUFFER_BEGIN_INFO{
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
    .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
};

VkClearValue clearColor = {
    0.0f,
    0.0f,
    0.0f,
    0.0f,
};