#pragma once

#include <cstdint>
#include <events/Event.hpp>
namespace Engine {
    struct MouseButtonEvent : Event {
        uint8_t button;
        bool pressed;
        float x;
        float y;
    };
} // namespace Engine
