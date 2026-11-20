#pragma once

#include <cstdint>
#include <memory>

namespace Engine {
    class Instance {
    public:
        struct InstanceInfo {
            const char* applicationName = "Blu Engine";
            uint32_t applicationVersionMajor = 1;
            uint32_t applicationVersionMinor = 0;
            uint32_t applicationVersionPatch = 0;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        Instance();

        ~Instance();

        Instance(const Instance&) = delete;
        Instance& operator=(const Instance&) = delete;
        Instance(Instance&&) = delete;
        Instance& operator=(Instance&&) = delete;

        void createInstance(const InstanceInfo& instanceInfo);
    };
} // namespace Engine
