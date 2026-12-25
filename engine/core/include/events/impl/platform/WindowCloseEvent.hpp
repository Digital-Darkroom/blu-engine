#pragma once

#include <events/Event.hpp>

#include <cstdint>

namespace Engine {
    struct WindowCloseEvent : Event {
        uint32_t windowId;
    };
} // namespace Engine
