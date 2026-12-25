#pragma once

#include <events/Event.hpp>

#include <cstdint>

namespace Engine {
    struct WindowResizeEvent : Event {
        uint32_t windowId;
        int width;
        int height;
    };
} // namespace Engine
