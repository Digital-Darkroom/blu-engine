#pragma once

#include <cstdint>
#include <memory>

namespace Engine {
    class Instance;

    class Renderer {
    public:
        struct Config {
            const char* applicationName = "Blu Engine";
            uint32_t applicationVersionMajor = 1;
            uint32_t applicationVersionMinor = 0;
            uint32_t applicationVersionPatch = 0;
        };

    private:
        std::unique_ptr<Instance> instance;

    public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        void init(const Config& config);
    };
} // namespace Engine
