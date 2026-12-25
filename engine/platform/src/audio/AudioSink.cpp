#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_error.h>
#include <audio/AudioSink.hpp>
#include <log/Logger.hpp>

namespace Engine {
    /**
     * @brief Creates SDL audio stream
     *
     * @param config Audio sink config
     * @return False on failure
     */
    bool AudioSink::init(const Config& config) {
        SDL_AudioSpec spec{.format = SDL_AUDIO_F32, .channels = config.channels, .freq = config.sampleRate};

        stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);

        if (!stream) {
            Logger::error("Failed to open audio stream: {}", SDL_GetError());
            return false;
        }

        return true;
    }

    /**
     * @brief Cleans up audio sink
     */
    void AudioSink::cleanUp() {
        SDL_DestroyAudioStream(stream);
        stream = nullptr;
    }

    void AudioSink::pause() {
        SDL_PauseAudioStreamDevice(stream);
    }

    void AudioSink::resume() {
        SDL_ResumeAudioStreamDevice(stream);
    }

    void AudioSink::setDevice(uint32_t deviceId) {
    }

    /**
     * @brief Push PCM samples
     *
     * @param data samples
     */
    void AudioSink::write(std::span<const float> data) {
        SDL_PutAudioStreamData(stream, data.data(), data.size_bytes());
    }
} // namespace Engine
