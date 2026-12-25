#pragma once

#include <events/Event.hpp>

#include <cstdint>
namespace Engine {
    struct MouseButtonEvent : Event {
        uint8_t button;
        bool pressed;
        float x;
        float y;
    };
} // namespace Engine
