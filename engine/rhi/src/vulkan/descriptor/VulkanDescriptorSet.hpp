#pragma once

#include <descriptor/DescriptorSet.hpp>
#include <device/Device.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct DescriptorSet::Impl {
        Device* device = nullptr;
        vk::raii::DescriptorSet descriptorSet = nullptr;
    };
} // namespace Engine
