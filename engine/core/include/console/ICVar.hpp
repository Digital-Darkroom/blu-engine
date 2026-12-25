#pragma once

#include <string>

namespace Engine {
    class ICVar {
      private:
        std::string name;

      public:
        explicit ICVar(std::string name)
            : name(std::move(name)) {
        }

        virtual ~ICVar() = default;

        const std::string& getName() const {
            return name;
        }
    };
} // namespace Engine
