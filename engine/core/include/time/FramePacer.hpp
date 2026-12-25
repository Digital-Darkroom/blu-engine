#pragma once

#include <chrono>
namespace Engine {
    class FramePacer {
      private:
        using clock = std::chrono::steady_clock;
        using duration = std::chrono::nanoseconds;

        uint32_t maxFps = 0;
        duration targetFrameTime;
        clock::time_point nextFrameTarget;

      public:
        explicit FramePacer(uint32_t maxFps)
            : maxFps(maxFps),
              nextFrameTarget(clock::now()) {
            static_assert(clock::is_steady);
        }

        void reset();

        void wait();

        void setMaxFps(uint32_t maxFps) {
            targetFrameTime = maxFps == 0 ? duration{0} : duration{1'000'000'000 / maxFps};
        }

        uint32_t getMaxFps() const {
            return maxFps;
        }
    };
} // namespace Engine
