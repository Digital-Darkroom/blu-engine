#pragma once

#include "vulkan/device/VulkanDevice.hpp"

#include <memory/Image.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>

namespace Engine {
    struct Image::Impl {
        VmaAllocator allocator = VK_NULL_HANDLE;
        VkImage image = VK_NULL_HANDLE;
        VmaAllocation allocation = VK_NULL_HANDLE;
    };
} // namespace Engine
