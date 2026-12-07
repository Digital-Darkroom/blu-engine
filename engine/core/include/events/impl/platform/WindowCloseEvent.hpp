#pragma once

#include <cstdint>
#include <events/Event.hpp>

namespace Engine {
    struct WindowCloseEvent : Event {
        uint32_t windowId;
    };
} // namespace Engine
