#pragma once

#include <SDL3/SDL_audio.h>

#include <cstdint>
#include <span>

namespace Engine {
    class AudioSink {
      public:
        struct Config {
            int sampleRate = 48'000;
            int channels = 2;
        };

      private:
        SDL_AudioStream* stream = nullptr;

      public:
        ~AudioSink() {
            cleanUp();
        }

        bool init(const Config& config);

        void resume();

        void pause();

        void cleanUp();

        void write(std::span<const float> data);

        void setDevice(uint32_t deviceId);
        void setChannels(uint32_t channels);
        void setSampleRate(uint32_t sampleRate);
    };
} // namespace Engine
