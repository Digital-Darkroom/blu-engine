#pragma once

#include <console/ICVar.hpp>
#include <events/EventBus.hpp>
#include <events/impl/console/CVarValueChangeEvent.hpp>
#include <magic_enum/magic_enum.hpp>

#include <sstream>
#include <string>
#include <type_traits>

namespace Engine {
    template <typename T>
    class CVar : public ICVar {
      private:
        T value;

      public:
        CVar(std::string name, T val)
            : ICVar(std::move(name)),
              value(std::move(val)) {
        }

        void setValue(T value) {
            this->value = value;

            CVarValueChangeEvent event;

            event.name = getName();

            EventBus::getInstance().dispatch(event);
        }

        void setValueFromString(const std::string& value) {
            if constexpr (std::is_same_v<std::string, T>) {
                setValue(value);
            } else if constexpr (std::is_enum_v<T>) {
                if (auto parsed = magic_enum::enum_cast<T>(value, magic_enum::case_insensitive)) {
                    setValue(*parsed);
                }
            } else {
                std::istringstream iss(value);
                T parsed{};

                if ((iss >> parsed) && (iss >> std::ws).eof()) {
                    setValue(std::move(parsed));
                }
            }
        }

        const T& getValue() const {
            return value;
        }
    };
} // namespace Engine
