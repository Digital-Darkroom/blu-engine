#pragma once

#include <display/Fence.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Fence::Impl {
        vk::raii::Semaphore timeline = nullptr;
        const vk::raii::Device* device = nullptr;
    };
} // namespace Engine
