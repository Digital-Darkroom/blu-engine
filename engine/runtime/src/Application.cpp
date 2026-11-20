#include <Application.hpp>
#include <Logger.hpp>
#include <Platform.hpp>
#include <StepTimer.hpp>

namespace Engine {
    Application::~Application() = default;

    int Application::run() {
        Logger::init({});

        Platform platform;

        if (!platform.init()) {
            Logger::error("Failed to initialize platform");
            Logger::shutdown();
            return 1;
        }

        if (!init()) {
            Logger::error("Failed to initialize");
            Logger::shutdown();
            return 1;
        }

        running = true;
        StepTimer timer(config.tickRate);

        while (running) {
            if (!platform.pollEvents())
                requestQuit();

            timer.advance();

            while (timer.shouldTick()) {
                tick();
            }

            update();
            render();
        }

        shutdown();
        platform.cleanUp();
        Logger::shutdown();

        return 0;
    }
} // namespace Engine
