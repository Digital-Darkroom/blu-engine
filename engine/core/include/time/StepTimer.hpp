#pragma once

#include <chrono>
#include <cstdint>

namespace Engine {
    class StepTimer {
      private:
        using clock = std::chrono::steady_clock;

        double fixedDeltaTime;
        double maxFrameTime;
        double accumulator = 0;
        double deltaTime = 0;
        clock::time_point previousTime;

      public:
        explicit StepTimer(uint32_t tickRate, double maxFrameTime = 0.25)
            : fixedDeltaTime(1 / static_cast<double>(tickRate)),
              maxFrameTime(maxFrameTime),
              previousTime(clock::now()) {
            static_assert(clock::is_steady);
        }

        void reset();

        void advance();

        bool shouldTick();

        double getFixedDeltaTime() const {
            return fixedDeltaTime;
        }

        double getDeltaTime() const {
            return deltaTime;
        }

        double getAlpha() const {
            return accumulator / fixedDeltaTime;
        }
    };
} // namespace Engine
