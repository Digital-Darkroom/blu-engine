#pragma once

#include <events/EventListener.hpp>
#include <events/impl/platform/WindowCloseEvent.hpp>

#include <cstdint>
#include <memory>
#include <string>

namespace Engine {
    class Application : public EventListener<WindowCloseEvent> {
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

        void onEvent(const WindowCloseEvent& event) override;

        int run();

        void requestQuit() {
            running = false;
        }

      protected:
        virtual bool init() {
            return true;
        }

        virtual void tick(double fixedDeltaTime) {
        }

        virtual void update(double deltaTime) {
        }

        virtual void shutdown() {
        }
    };
} // namespace Engine
