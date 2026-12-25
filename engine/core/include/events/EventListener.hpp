#pragma once

#include <events/Event.hpp>

#include <concepts>
#include <cstdint>

namespace Engine {
    enum class ListenerPriority : uint32_t {
        LOW = 0,
        NORMAL = 1,
        HIGH = 2,
        VERY_HIGH = 3,
    };

    template <typename T>
    concept SubclassOfEvent = std::derived_from<T, Event> && !std::same_as<T, Event>;

    template <SubclassOfEvent T>
    class EventListener {
      public:
        virtual ~EventListener() = default;

        virtual void onEvent(const T& event) = 0;
    };
} // namespace Engine
