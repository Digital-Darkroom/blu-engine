#include <Logger.hpp>
#include <Platform.hpp>
#include <SDL3/SDL_init.h>
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_video.h"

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
     * @brief Cleans up SDL
     *
     * @note Cleanup all SDL windows before running
     */
    void Platform::cleanUp() {
        int openWindowCount = 0;
        SDL_Window** openWindows = SDL_GetWindows(&openWindowCount);
        SDL_free(openWindows);

        if (openWindowCount > 0)
            Logger::debug("Windows still open on platform shutdown");

        SDL_Quit();
    }
} // namespace Engine
