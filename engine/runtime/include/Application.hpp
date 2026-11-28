#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace Engine {
    class Application {
    public:
        struct Config {
            std::string title;
            uint32_t versionMajor;
            uint32_t versionMinor;
            uint32_t versionPatch;
            uint32_t tickRate;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    private:
        Config config;
        bool running = false;

    public:
        explicit Application(Config config);

        virtual ~Application();

        int run();

        void requestQuit() { running = false; }

    protected:
        virtual bool init() { return true; }

        virtual void tick() {}

        virtual void update() {}

        virtual void shutdown() {}
    };
} // namespace Engine
