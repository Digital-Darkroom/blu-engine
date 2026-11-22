#pragma once

#include <device/Device.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Device::Impl {
        vk::raii::PhysicalDevice physicalDevice = nullptr;
        vk::raii::Device device = nullptr;
        vk::raii::Queue graphicsQueue = nullptr;
    };
} // namespace Engine
