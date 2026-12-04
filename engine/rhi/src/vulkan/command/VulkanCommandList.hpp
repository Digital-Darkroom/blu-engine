#pragma once

#include <command/CommandList.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "display/Swapchain.hpp"

namespace Engine {
    struct CommandList::Impl {
        vk::raii::CommandBuffer commandBuffer = nullptr;
        vk::raii::CommandPool commandPool = nullptr;
        Swapchain* currentSwapChain = nullptr;
        uint32_t currentImageIndex = 0;
    };
} // namespace Engine
