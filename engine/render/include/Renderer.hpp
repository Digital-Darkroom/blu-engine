#pragma once

#include <cstdint>
#include <events/EventListener.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>
#include <memory>
#include <vector>

namespace Engine {
    class Instance;
    class Device;
    class Window;
    class Swapchain;
    class CommandList;
    class Semaphore;
    class Fence;

    class Renderer : public EventListener<WindowResizeEvent> {
    public:
        struct Config {
            Window& window;
            const char* applicationName = "Blu Engine";
            uint32_t applicationVersionMajor = 1;
            uint32_t applicationVersionMinor = 0;
            uint32_t applicationVersionPatch = 0;
        };

    private:
        std::unique_ptr<Instance> instance;
        std::unique_ptr<Device> device;
        std::unique_ptr<Swapchain> swapChain;
        std::vector<std::unique_ptr<Fence>> inFlightFences;
        std::vector<std::unique_ptr<Semaphore>> presentCompleteSemaphores;
        std::vector<std::unique_ptr<Semaphore>> renderFinishedSemaphores;
        std::vector<std::unique_ptr<CommandList>> commandLists;
        uint32_t frameIndex = 0;
        bool frameBufferResized = false;
        Window* window = nullptr;

    public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        bool init(const Config& config);
        void syncScene();
        void renderFrame();
        void cleanUp();

        void onEvent(const WindowResizeEvent& event) override;
    };
} // namespace Engine
