#pragma once

#include <cstdint>
#include <events/Event.hpp>

namespace Engine {
    struct KeyReleaseEvent : Event {
        uint32_t keyCode;
    };
} // namespace Engine
