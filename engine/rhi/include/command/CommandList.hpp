#pragma once

#include <descriptor/DescriptorSet.hpp>
#include <glm/vec4.hpp>
#include <memory/Buffer.hpp>
#include <pipeline/PipelineLayout.hpp>

#include <cstdint>
#include <memory>

namespace Engine {
    class Swapchain;
    class Device;
    class Pipeline;

    class CommandList {
        friend class Device;

      public:
        // NOTE not needed cus i decide to scrap
        /*enum class QueueType {
            GRAPHICS,
            COMPUTE,
            COPY,
        };*/

        struct RenderingInfo {
            Swapchain& swapchain;
            uint32_t imageIndex = 0;
            glm::vec4 clearColor;
        };

        struct CommandListInfo {
            // QueueType queueType = QueueType::GRAPHICS;
        };

        enum class IndexType {
            UINT32,
            UINT16,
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

        bool createCommandList(Device& device, const CommandListInfo& commandListInfo);

        void begin();

        void end();

        void copyBuffer(const Buffer& src, const Buffer& dst, uint64_t size);

        void beginRendering(const RenderingInfo& renderingInfo);

        void bindPipeline(const Pipeline& pipeline);

        void bindDescriptorSet(const PipelineLayout& layout, uint32_t setIndex, const DescriptorSet& set);

        void setViewport(float x, float y, float width, float height, float minDepth = 0, float maxDepth = 1);

        void setScissor(int x, int y, uint32_t width, uint32_t height);

        [[deprecated("Use draw indexed instead")]]
        void
        draw(uint32_t vertexCount, uint32_t instanceCount = 1, uint32_t firstVertex = 0, uint32_t firstInstace = 0);

        // TODO replace with vertex pulling
        void bindVertexBuffer(const Buffer& buffer, uint32_t binding = 0);

        void bindIndexBuffer(const Buffer& buffer, IndexType type);

        void drawIndexed(
            uint32_t indexCount,
            uint32_t instanceCount = 1,
            uint32_t firstIndex = 0,
            uint32_t firstInstance = 0
        );

        void endRendering();

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
