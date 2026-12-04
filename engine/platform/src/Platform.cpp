#include <Platform.hpp>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <log/Logger.hpp>

namespace Engine {
    /**
     * @brief Initializes SDL
     *
     * @return False on failure
     */
    bool Platform::init() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            Logger::error("Error initializing platform: {}", SDL_GetError());
            return false;
        }

        return true;
    }

    /**
     * @brief Polls SDL events
     *
     * @return False if requested to close else true
     */
    bool Platform::pollEvents() {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                    return false;
            }
        }

        return true;
    }

    /**
     * @brief Cleans up SDL
     *
     * @note Cleanup all SDL windows before running
     */
    void Platform::cleanUp() {
        int openWindowCount = 0;
        SDL_Window** openWindows = SDL_GetWindows(&openWindowCount);
        SDL_free(openWindows);

        if (openWindowCount > 0)
            Logger::debug("Window(s) still open on platform shutdown");

        SDL_Quit();
    }
} // namespace Engine
