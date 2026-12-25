#pragma once

#include "display/Swapchain.hpp"

#include <command/CommandList.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct CommandList::Impl {
        vk::raii::CommandPool commandPool = nullptr;
        vk::raii::CommandBuffer commandBuffer = nullptr;
        Swapchain* currentSwapChain = nullptr;
        uint32_t currentImageIndex = 0;
    };
} // namespace Engine
