#pragma once

#include <cstdint>
#include <string>

struct SDL_Window;

namespace Engine {
    class Window {
    public:
        struct Config {
            std::string title = "";
            uint32_t width = 800;
            uint32_t height = 600;
            bool resizable = true;
            bool highDpi = true;
        };

    private:
        Config config;
        SDL_Window* window = nullptr;
        uint32_t windowId = 0;

    public:
        explicit Window(const Config& config) : config(config) {}

        ~Window() { cleanUp(); }

        bool init();

        void cleanUp();

        SDL_Window* getWindow() { return window; }

        const SDL_Window* getWindow() const { return window; }
    };
} // namespace Engine
