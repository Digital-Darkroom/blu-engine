#include "events/impl/platform/KeyPressEvent.hpp"
#include "events/impl/platform/KeyReleaseEvent.hpp"
#include "events/impl/platform/MouseButtonEvent.hpp"
#include "events/impl/platform/MouseMoveEvent.hpp"

#include <Platform.hpp>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <events/EventBus.hpp>
#include <events/impl/Events.hpp>
#include <log/Logger.hpp>

namespace Engine {
    /**
     * @brief Initializes SDL
     *
     * @return False on failure
     */
    bool Platform::init() {
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
            Logger::error("Error initializing platform: {}", SDL_GetError());
            return false;
        }

        return true;
    }

    /**
     * @brief Polls SDL events
     *
     */
    void Platform::pollEvents() {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
                    WindowCloseEvent windowCloseEvent;

                    windowCloseEvent.windowId = event.window.windowID;

                    EventBus::getInstance().dispatch<WindowCloseEvent>(windowCloseEvent);
                    break;
                }
                case SDL_EVENT_WINDOW_RESIZED: {
                    WindowResizeEvent windowResizeEvent;

                    windowResizeEvent.windowId = event.window.windowID;
                    windowResizeEvent.width = event.window.data1;
                    windowResizeEvent.height = event.window.data2;

                    EventBus::getInstance().dispatch<WindowResizeEvent>(windowResizeEvent);
                    break;
                }
                case SDL_EVENT_KEY_DOWN: {
                    KeyPressEvent keyPressEvent;

                    keyPressEvent.keyCode = event.key.key;
                    keyPressEvent.repeat = event.key.repeat;

                    EventBus::getInstance().dispatch<KeyPressEvent>(keyPressEvent);
                    break;
                }
                case SDL_EVENT_KEY_UP: {
                    KeyReleaseEvent keyReleaseEvent;

                    keyReleaseEvent.keyCode = event.key.key;

                    EventBus::getInstance().dispatch<KeyReleaseEvent>(keyReleaseEvent);
                    break;
                }
                case SDL_EVENT_MOUSE_MOTION: {
                    MouseMoveEvent mouseMoveEvent;

                    mouseMoveEvent.x = event.motion.x;
                    mouseMoveEvent.y = event.motion.y;
                    mouseMoveEvent.xRel = event.motion.xrel;
                    mouseMoveEvent.yRel = event.motion.yrel;

                    EventBus::getInstance().dispatch<MouseMoveEvent>(mouseMoveEvent);
                    break;
                }
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                case SDL_EVENT_MOUSE_BUTTON_UP: {
                    MouseButtonEvent mouseButtonEvent;

                    mouseButtonEvent.button = event.button.button;
                    mouseButtonEvent.pressed = (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
                    mouseButtonEvent.x = event.button.x;
                    mouseButtonEvent.y = event.button.y;

                    EventBus::getInstance().dispatch<MouseButtonEvent>(mouseButtonEvent);
                    break;
                }
                default:
                    break;
            }
        }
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

        if (openWindowCount > 0) {
            Logger::debug("Window(s) still open on platform shutdown");
        }

        SDL_Quit();
    }
} // namespace Engine
