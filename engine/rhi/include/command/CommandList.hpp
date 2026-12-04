#pragma once

#include <cstdint>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <glm/vec4.hpp>
#include <memory>

namespace Engine {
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
            Swapchain* swapchain = nullptr;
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
        bool createCommandList(const CommandListInfo& commandListInfo);

        void begin();

        void end();

        void beginRendering(const RenderingInfo& renderingInfo);

        void endRendering();

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
