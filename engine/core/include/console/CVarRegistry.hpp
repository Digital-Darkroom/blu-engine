#pragma once

#include <console/CVar.hpp>
#include <console/ICVar.hpp>

#include <memory>
#include <string>
#include <unordered_map>

namespace Engine {
    class CVarRegistry {
      private:
        static CVarRegistry instance;
        std::unordered_map<std::string, std::unique_ptr<ICVar>> cvars;

      public:
        void init();

        template <typename T>
        void registerCVar(std::string name, T value) {
            auto cvar = std::make_unique<CVar<T>>(name, std::move(value));

            cvars.emplace(std::move(name), std::move(cvar));
        }

        template <typename T>
        CVar<T>* getCVarByName(const std::string& name) {
            auto it = cvars.find(name);

            if (it == cvars.end()) {
                return nullptr;
            }

            return dynamic_cast<CVar<T>*>(it->second.get());
        }

        static CVarRegistry& getInstance() {
            return instance;
        }
    };
} // namespace Engine
