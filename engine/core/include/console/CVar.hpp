#pragma once

#include <console/ICVar.hpp>
#include <events/EventBus.hpp>
#include <events/impl/console/CVarValueChangeEvent.hpp>
#include <string>

namespace Engine {
    template<typename T>
    class CVar : public ICVar {
    private:
        T value;

    public:
        CVar(std::string name, T val) : ICVar(std::move(name)), value(std::move(val)) {}

        void setValue(T value) {
            this->value = value;

            CVarValueChangeEvent event;

            event.name = getName();

            EventBus::getInstance().dispatch(event);
        }

        const T& getValue() const { return value; }
    };
} // namespace Engine
