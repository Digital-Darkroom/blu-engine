#pragma once

#include <memory/Buffer.hpp>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan_core.h>

namespace Engine {
    struct Buffer::Impl {
        VmaAllocator allocator = VK_NULL_HANDLE;
        VkBuffer buffer = VK_NULL_HANDLE;
        VmaAllocation allocation = VK_NULL_HANDLE;

        uint64_t size = 0;
        void* mappedMemory = nullptr;
        MemoryUsage usage = MemoryUsage::GPU_ONLY;
    };
} // namespace Engine
