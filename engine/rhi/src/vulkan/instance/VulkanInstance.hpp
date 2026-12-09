#pragma once

#include <instance/Instance.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Instance::Impl {
        vk::raii::Context context;
        vk::raii::Instance instance = nullptr;
        vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
        vk::raii::SurfaceKHR surface = nullptr;
        bool hasSwapchainColorSpace = false;
    };
} // namespace Engine
