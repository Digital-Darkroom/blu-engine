#pragma once

#include <cstdint>

namespace Engine {
    class Application {
    public:
        struct Config {
            uint32_t tickRate;
        };

    private:
        Config config;
        bool running = false;

    public:
        explicit Application(Config config) : config(config) {}

        virtual ~Application();

        int run();

        void requestQuit() { running = false; }

    protected:
        virtual bool init() { return true; }

        virtual void tick() {}

        virtual void update() {}

        virtual void render() {}

        virtual void shutdown() {}
    };
} // namespace Engine
