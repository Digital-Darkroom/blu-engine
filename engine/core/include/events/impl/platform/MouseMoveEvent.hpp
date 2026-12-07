#pragma once

#include <events/Event.hpp>

namespace Engine {
    struct MouseMoveEvent : Event {
        float x;
        float y;
        float xRel;
        float yRel;
    };
} // namespace Engine
