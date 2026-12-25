#pragma once

#include <display/Swapchain.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

#include <vector>

namespace Engine {
    struct Swapchain::Impl {
        vk::raii::SwapchainKHR swapchain = nullptr;
        std::vector<vk::Image> swapchainImages;
        std::vector<vk::raii::ImageView> swapchainImageViews;
        vk::SurfaceFormatKHR swapchainSurfaceFormat;
        vk::Extent2D swapchainExtent;
        std::vector<vk::raii::Semaphore> acquireSemaphores;
        std::vector<vk::raii::Semaphore> presentSemaphores;
        uint32_t acquireIndex = 0;
        uint32_t currentImageIndex = 0;
    };
} // namespace Engine
