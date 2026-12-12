#pragma once

#include <pipeline/Pipeline.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Pipeline::Impl {
        vk::raii::Pipeline pipeline = nullptr;
    };
} // namespace Engine
