#pragma once

#include <log/Logger.hpp>
#include <vulkan/vulkan.hpp>

#define VK_TRY_OR(fallback, ...)                                                                                       \
    do {                                                                                                               \
        try {                                                                                                          \
            __VA_ARGS__;                                                                                               \
        } catch (const vk::SystemError& error) {                                                                       \
            Engine::Logger::error("{} @ {}:{}", error.what(), __FILE__, __LINE__);                                     \
            return fallback;                                                                                           \
        }                                                                                                              \
    } while (0)

#define VK_TRY(...) VK_TRY_OR(false, __VA_ARGS__)
