#pragma once

#include <string>

namespace Engine {
    class ICvar {
    private:
        std::string name;

    public:
        explicit ICvar(std::string name) : name(std::move(name)) {}

        virtual ~ICvar() = default;

        const std::string& getName() const { return name; }
    };
} // namespace Engine
