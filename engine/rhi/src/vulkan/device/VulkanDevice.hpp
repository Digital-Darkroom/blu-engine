#pragma once

#include <device/Device.hpp>
#include <log/Logger.hpp>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Device::Impl {
        vk::raii::PhysicalDevice physicalDevice = nullptr;
        vk::raii::Device device = nullptr;
        vk::raii::Queue graphicsQueue = nullptr;
        vk::raii::DescriptorPool descriptorPool = nullptr;
        uint32_t queueIndex = 0;
        VmaAllocator allocator = VK_NULL_HANDLE;
    };
} // namespace Engine
