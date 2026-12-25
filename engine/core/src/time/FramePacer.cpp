#include <SDL3/SDL_timer.h>
#include <time/FramePacer.hpp>

#include <chrono>

namespace Engine {
    /**
     * @brief Resets frame pacer
     */
    void FramePacer::reset() {
        nextFrameTarget = clock::now();
    }

    /**
     * @brief Sleeps until next frame time
     */
    void FramePacer::wait() {
        if (targetFrameTime.count() == 0) {
            return;
        }

        nextFrameTarget += targetFrameTime;

        auto now = clock::now();

        if (now >= nextFrameTarget) {
            nextFrameTarget = now;
            return;
        }

        auto remaining = std::chrono::duration_cast<duration>(nextFrameTarget - now);

        SDL_DelayPrecise(remaining.count());
    }
} // namespace Engine
