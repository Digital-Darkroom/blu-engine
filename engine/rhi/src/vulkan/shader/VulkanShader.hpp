#pragma once

#include <shader/Shader.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Shader::Impl {
        vk::raii::ShaderModule module = nullptr;
        ShaderStage stage;
        std::string entryPoint;
    };
} // namespace Engine
