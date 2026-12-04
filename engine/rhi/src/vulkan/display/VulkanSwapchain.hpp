#pragma once

#include <display/Swapchain.hpp>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/vulkan.hpp"

namespace Engine {
    struct Swapchain::Impl {
        vk::raii::SwapchainKHR swapchain = nullptr;
        std::vector<vk::Image> swapchainImages;
        std::vector<vk::raii::ImageView> swapchainImageViews;
        vk::SurfaceFormatKHR swapchainSurfaceFormat;
        vk::Extent2D swapchainExtent;
    };
} // namespace Engine
