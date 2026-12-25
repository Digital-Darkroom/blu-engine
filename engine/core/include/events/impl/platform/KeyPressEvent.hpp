#pragma once

#include <events/Event.hpp>

#include <cstdint>

namespace Engine {
    struct KeyPressEvent : Event {
        uint32_t keyCode;
        bool repeat;
    };
} // namespace Engine
