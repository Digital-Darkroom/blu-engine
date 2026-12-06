#pragma once

#include <display/Semaphore.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Semaphore::Impl {
        vk::raii::Semaphore semaphore = nullptr;
    };
} // namespace Engine
