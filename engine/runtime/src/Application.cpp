#include <Application.hpp>
#include <Platform.hpp>
#include <Renderer.hpp>
#include <audio/AudioSink.hpp>
#include <console/CVarRegistry.hpp>
#include <events/EventBus.hpp>
#include <events/impl/platform/WindowCloseEvent.hpp>
#include <log/Logger.hpp>
#include <mimalloc.h>
#include <time/FramePacer.hpp>
#include <time/StepTimer.hpp>
#include <window/Window.hpp>

#include <memory>
#ifdef _WIN32
#    include <mimalloc-new-delete.h>
#    include <mimalloc-override.h>
#endif

namespace Engine {
    struct Application::Impl {
        Platform platform;
        Window window;
        Renderer renderer;
        AudioSink sink;
    };

    Application::Application(Config config)
        : impl(std::make_unique<Impl>()),
          config(config) {
    }

    Application::~Application() = default;

    int Application::run() {
        (void) mi_version(); // make sure mimalloc gets compiled

        EventBus::getInstance().addListener<WindowCloseEvent>(this);

#ifndef NDEBUG
        Logger::Level minLevel = Logger::Level::Trace;
#else
        Logger::Level minLevel = Logger::Level::Info;
#endif

        Logger::init({.minLevel = minLevel});

        CVarRegistry::getInstance().init();

        if (!impl->platform.init()) {
            Logger::error("Failed to initialize platform");
            Logger::shutdown();
            return 1;
        }

        if (!impl->window.init({config.title})) {
            Logger::error("Failed to initialize window");
            Logger::shutdown();
            return 1;
        }

        if (!impl->renderer.init(
                impl->window,
                {.applicationName = config.title.c_str(),
                 .applicationVersionMajor = config.versionMajor,
                 .applicationVersionMinor = config.versionMinor,
                 .applicationVersionPatch = config.versionPatch}
            )) {
            Logger::error("Failed to initialize renderer");
            Logger::shutdown();
            return 1;
        }

        if (!impl->sink.init({.sampleRate = 48'000, .channels = 2})) {
            Logger::error("Failed to initialize audio sink");
            Logger::shutdown();
        }

        if (!init()) {
            Logger::error("Failed to initialize");
            Logger::shutdown();
            return 1;
        }

        auto maxFps = CVarRegistry::getInstance()
                          .getCVarByName<uint32_t>("max_fps")
                          ->getValue();

        running = true;
        StepTimer timer(config.tickRate);
        FramePacer pacer(maxFps);

        while (running) {
            pacer.setMaxFps(maxFps);
            pacer.wait();

            impl->platform.pollEvents();

            timer.advance();

            while (timer.shouldTick()) {
                tick(timer.getFixedDeltaTime());
            }

            update(timer.getDeltaTime());

            impl->renderer.syncScene(timer.getAlpha());
            impl->renderer.renderFrame(impl->window);
        }

        shutdown();
        impl->renderer.cleanUp();
        Logger::shutdown();

        return 0;
    }

    void Application::onEvent(const WindowCloseEvent& windowCloseEvent) {
        requestQuit();
    }
} // namespace Engine
