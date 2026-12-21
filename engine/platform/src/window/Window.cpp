#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>
#include <log/Logger.hpp>
#include <window/Window.hpp>

namespace Engine {
    /**
     * @brief Creates SDL Window
     *
     * @return False on failure else true
     */
    bool Window::init() {
        SDL_WindowFlags flags = 0;

        if (config.resizable)
            flags |= SDL_WINDOW_RESIZABLE;

        if (config.highDpi)
            flags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;

        window = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);

        if (!window) {
            Logger::error("Error creating window: {}", SDL_GetError());
            return false;
        }

        windowId = SDL_GetWindowID(window);
        return true;
    }

    /**
     * @brief Shutsdown the current window
     */
    void Window::cleanUp() {
        SDL_DestroyWindow(window);

        window = nullptr;
        windowId = 0;
    }
} // namespace Engine
