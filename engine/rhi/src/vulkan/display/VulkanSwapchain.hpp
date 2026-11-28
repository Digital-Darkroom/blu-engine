#pragma once

#include <display/Swapchain.hpp>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Swapchain::Impl {
        vk::raii::SwapchainKHR swapchain = nullptr;
        std::vector<vk::Image> swapchainImages;
        vk::SurfaceFormatKHR swapchainSurfaceFormat;
        vk::Extent2D swapchainExtent;
    };
} // namespace Engine
