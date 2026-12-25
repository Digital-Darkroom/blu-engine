#pragma once

#include <events/EventListener.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>
#include <types/GpuStructs.hpp>

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace Engine {
    class Instance;
    class Device;
    class Window;
    class Swapchain;
    class CommandList;
    class Fence;
    class PipelineLayout;
    class Pipeline;
    class Buffer;
    class DescriptorSet;
    class DescriptorSetLayout;

    class Renderer : private EventListener<WindowResizeEvent> {
      public:
        struct Config {
            const char* applicationName = "Blu Engine";
            uint32_t applicationVersionMajor = 1;
            uint32_t applicationVersionMinor = 0;
            uint32_t applicationVersionPatch = 0;
        };

      private:
        static constexpr const uint32_t FRAMES_IN_FLIGHT = 3;

        std::unique_ptr<Instance> instance;
        std::unique_ptr<Device> device;
        std::unique_ptr<Swapchain> swapChain;
        std::unique_ptr<Fence> frameFence;
        std::unique_ptr<PipelineLayout> pipelineLayout;
        std::unique_ptr<Pipeline> pipeline;
        std::unique_ptr<Buffer> vertexBuffer;
        std::unique_ptr<Buffer> indexBuffer;
        std::unique_ptr<DescriptorSetLayout> frameSetLayout;
        uint64_t nextFenceValue = 0;
        std::array<uint64_t, FRAMES_IN_FLIGHT> frameFenceValues{};
        std::vector<std::unique_ptr<CommandList>> commandLists;
        std::vector<std::unique_ptr<Buffer>> uniformBuffers;
        std::vector<std::unique_ptr<DescriptorSet>> descriptorSets;
        uint32_t frameIndex = 0;
        bool frameBufferResized = false;

      public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        bool init(Window& window, const Config& config);
        void syncScene(double alpha);
        void renderFrame(Window& window);
        void cleanUp();

        void onEvent(const WindowResizeEvent& event) override;
    };
} // namespace Engine
