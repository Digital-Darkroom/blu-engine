#pragma once

#include <cstdint>
#include <glm/vec4.hpp>
#include <memory>

namespace Engine {
    class Swapchain;
    class Device;
    class Pipeline;

    class CommandList {
        friend class Device;

    public:
        // NOTE no-op for now as queue can only clear screen
        enum class QueueType {
            GRAPHICS,
            COMPUTE,
            COPY,
        };

        struct RenderingInfo {
            Swapchain& swapchain;
            uint32_t imageIndex = 0;
            glm::vec4 clearColor;
        };

        struct CommandListInfo {
            Device& device;
            QueueType queueType = QueueType::GRAPHICS;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        CommandList();

        ~CommandList();

        CommandList(const CommandList&) = delete;
        CommandList& operator=(const CommandList&) = delete;
        CommandList(CommandList&&) = delete;
        CommandList& operator=(CommandList&&) = delete;

        bool createCommandList(const CommandListInfo& commandListInfo);

        void begin();

        void end();

        void beginRendering(const RenderingInfo& renderingInfo);

        void bindPipeline(const Pipeline& pipeline);

        void setViewport(float x, float y, float width, float height, float minDepth = 0, float maxDepth = 1);

        void setScissor(int x, int y, uint32_t width, uint32_t height);

        void draw(uint32_t vertexCount, uint32_t instanceCount = 1, uint32_t firstVertex = 0,
                  uint32_t firstInstace = 0);

        void endRendering();

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
