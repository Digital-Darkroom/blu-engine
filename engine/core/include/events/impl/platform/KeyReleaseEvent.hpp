#pragma once

#include <events/Event.hpp>

#include <cstdint>

namespace Engine {
    struct KeyReleaseEvent : Event {
        uint32_t keyCode;
    };
} // namespace Engine
