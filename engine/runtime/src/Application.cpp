#include <Application.hpp>
#include <Logger.hpp>
#include <StepTimer.hpp>

namespace Engine {
    Application::~Application() = default;

    int Application::run() {
        Logger::init({});

        if (!init()) {
            Logger::error("Failed to initialize");
            Logger::shutdown();
            return 1;
        }

        running = true;
        StepTimer timer(config.tickRate);

        while (running) {
            timer.advance();

            while (timer.shouldTick()) {
                tick();
            }

            update();
            render();
        }

        shutdown();
        Logger::shutdown();

        return 0;
    }
} // namespace Engine
