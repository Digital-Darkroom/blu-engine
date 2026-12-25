#pragma once

#include <events/EventListener.hpp>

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

        enum class FullscreenMode {
            WINDOWED,
            WINDOWED_FULLSCREEN,
            FULLSCREEN,
        };

      private:
        SDL_Window* window = nullptr;
        uint32_t windowId = 0;

      public:
        ~Window() {
            cleanUp();
        }

        bool init(const Config& config);

        void cleanUp();

        void setTitle(const std::string& title);

        void setDimensions(uint32_t width, uint32_t height);

        void setFullscreen(FullscreenMode mode);

        void setDisplay(uint32_t displayIndex);

        SDL_Window* getWindow() {
            return window;
        }

        const SDL_Window* getWindow() const {
            return window;
        }
    };
} // namespace Engine
