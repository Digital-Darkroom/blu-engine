#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>
#include <events/impl/console/CVarValueChangeEvent.hpp>
#include <log/Logger.hpp>
#include <window/Window.hpp>

#include <cstdint>

namespace Engine {
    /**
     * @brief Creates SDL Window
     *
     * @return False on failure else true
     */
    bool Window::init(const Config& config) {
        SDL_WindowFlags flags = 0;

        if (config.resizable) {
            flags |= SDL_WINDOW_RESIZABLE;
        }

        if (config.highDpi) {
            flags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
        }

        window = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);

        if (!window) {
            Logger::error("Error creating window: {}", SDL_GetError());
            return false;
        }

        windowId = SDL_GetWindowID(window);

        return true;
    }

    void Window::setTitle(const std::string& title) {
        SDL_SetWindowTitle(window, title.c_str());
    }

    void Window::setDimensions(uint32_t width, uint32_t height) {
        SDL_SetWindowSize(window, width, height);
    }

    void Window::setFullscreen(FullscreenMode mode) {
        switch (mode) {
            case FullscreenMode::WINDOWED:
                SDL_SetWindowFullscreen(window, false);
                break;
            case FullscreenMode::WINDOWED_FULLSCREEN:
                SDL_SetWindowFullscreenMode(window, nullptr);
                SDL_SetWindowFullscreen(window, true);
                break;
            case FullscreenMode::FULLSCREEN:
                SDL_DisplayID id = SDL_GetDisplayForWindow(window);

                if (id == 0) {
                    id = SDL_GetPrimaryDisplay();
                }

                int width = 0;
                int height = 0;

                SDL_GetWindowSize(window, &width, &height);

                SDL_DisplayMode mode{};

                SDL_GetClosestFullscreenDisplayMode(id, width, height, 0, true, &mode);

                SDL_SetWindowFullscreenMode(window, &mode);
                SDL_SetWindowFullscreen(window, true);
                break;
        }
    }

    void Window::setDisplay(uint32_t displayIndex) {
        int count = 0;

        SDL_DisplayID* displays = SDL_GetDisplays(&count);

        SDL_DisplayID target = displays[displayIndex];

        if (SDL_GetDisplayForWindow(window) == target) {
            return;
        }

        SDL_WindowFlags flags = SDL_GetWindowFlags(window);
        const SDL_DisplayMode* fullscreenMode = SDL_GetWindowFullscreenMode(window);

        if ((flags & SDL_WINDOW_FULLSCREEN) && fullscreenMode != nullptr) {
            SDL_DisplayMode mode{};

            SDL_GetClosestFullscreenDisplayMode(
                target,
                fullscreenMode->w,
                fullscreenMode->h,
                fullscreenMode->refresh_rate,
                true,
                &mode
            );

            SDL_SetWindowFullscreenMode(window, &mode);

            return;
        }

        bool maximized = (flags & SDL_WINDOW_MAXIMIZED) != 0;

        if (maximized) {
            SDL_RestoreWindow(window);
        }

        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED_DISPLAY(target), SDL_WINDOWPOS_CENTERED_DISPLAY(target));

        if (maximized) {
            SDL_MaximizeWindow(window);
        }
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
