#pragma once

#include <descriptor/DescriptorSetLayout.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct DescriptorSetLayout::Impl {
        vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
    };
} // namespace Engine
