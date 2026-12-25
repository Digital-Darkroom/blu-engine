#pragma once

#include <events/Event.hpp>

#include <string>

namespace Engine {
    struct CVarValueChangeEvent : Event {
        std::string name;
    };
} // namespace Engine
