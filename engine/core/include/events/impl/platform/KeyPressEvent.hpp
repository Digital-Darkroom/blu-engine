#pragma once

#include <cstdint>
#include <events/Event.hpp>

namespace Engine {
    struct KeyPressEvent : Event {
        uint32_t keyCode;
        bool repeat;
    };
} // namespace Engine
