#pragma once

#include <pipeline/PipelineLayout.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct PipelineLayout::Impl {
        vk::raii::PipelineLayout layout = nullptr;
    };
} // namespace Engine
