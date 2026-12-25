#pragma once

#include <events/Event.hpp>
#include <events/EventListener.hpp>

#include <algorithm>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace Engine {
    class EventBus {
      private:
        struct ListenerEntry {
            void* listener;
            ListenerPriority priority;
        };

        static EventBus instance;
        std::unordered_map<std::type_index, std::vector<ListenerEntry>> listeners;

      public:
        template <SubclassOfEvent T>
        void dispatch(const T& event) {
            auto itr = listeners.find(typeid(T));

            if (itr == listeners.end()) {
                return;
            }

            for (const auto& entry : itr->second) {
                static_cast<EventListener<T>*>(entry.listener)->onEvent(event);
            }
        }

        template <SubclassOfEvent T>
        void addListener(EventListener<T>* listener, ListenerPriority priority = ListenerPriority::NORMAL) {
            auto& list = listeners[typeid(T)];

            auto pos = std::ranges::upper_bound(list, priority, std::greater{}, &ListenerEntry::priority);

            list.insert(pos, ListenerEntry{listener, priority});
        }

        template <SubclassOfEvent T>
        void removeListener(EventListener<T>* listener) {
            auto itr = listeners.find(typeid(T));

            if (itr != listeners.end()) {
                std::erase_if(itr->second, [listener](const ListenerEntry& entry) {
                    return entry.listener == listener;
                });
            }
        }

        static EventBus& getInstance() {
            return instance;
        }
    };
} // namespace Engine
