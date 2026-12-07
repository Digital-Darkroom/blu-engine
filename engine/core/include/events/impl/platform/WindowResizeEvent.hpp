#pragma once

#include <cstdint>
#include <events/Event.hpp>

namespace Engine {
    struct WindowResizeEvent : Event {
        uint32_t windowId;
        int width;
        int height;
    };
} // namespace Engine
