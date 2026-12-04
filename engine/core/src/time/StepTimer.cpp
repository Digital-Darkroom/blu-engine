#include <time/StepTimer.hpp>

namespace Engine {
    /**
     * @brief Resets timer
     */
    void StepTimer::reset() {
        previousTime = clock::now();
        accumulator = 0;
        deltaTime = 0;
    }

    /**
     * @brief Updates timer
     */
    void StepTimer::advance() {
        auto currentTime = clock::now();

        deltaTime = std::chrono::duration<double>(currentTime - previousTime).count();
        previousTime = currentTime;
        accumulator += std::min(deltaTime, maxFrameTime);
    }

    bool StepTimer::shouldTick() {
        if (accumulator >= fixedDeltaTime) {
            accumulator -= fixedDeltaTime;
            return true;
        }

        return false;
    }
} // namespace Engine
