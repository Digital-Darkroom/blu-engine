#pragma once

#include <command/CommandList.hpp>
#include <display/Fence.hpp>
#include <display/Semaphore.hpp>
#include <display/Swapchain.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    class Device {
        friend class Swapchain;
        friend class CommandList;
        friend class Semaphore;
        friend class Fence;

    public:
        struct DeviceInfo {
            Instance& instance;
        };

        struct SubmitInfo {
            CommandList& commandList;
            Semaphore& waitSemaphore;
            Semaphore& signalSemaphore;
            Fence& fence;
        };

        struct PresentInfo {
            Swapchain& swapchain;
            Semaphore& waitSemaphore;
            uint32_t imageIndex;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        Device();

        ~Device();

        Device(const Device&) = delete;
        Device& operator=(const Device&) = delete;
        Device(Device&&) = delete;
        Device& operator=(Device&&) = delete;

        bool createDevice(const DeviceInfo& deviceInfo);

        bool submit(const SubmitInfo& submitInfo);

        bool present(const PresentInfo& presentInfo);

        void waitIdle();

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
