#pragma once

#include <display/Fence.hpp>
#include <display/Swapchain.hpp>
#include <instance/Instance.hpp>

#include <memory>

namespace Engine {
    class CommandList;

    class Device {
        friend class Swapchain;
        friend class CommandList;
        friend class Semaphore;
        friend class Fence;

      public:
        struct SubmitInfo {
            CommandList& commandList;
            Swapchain& presentTarget;
            Fence& fence;
            uint64_t fenceValue;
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

        bool createDevice(Instance& instance);

        bool submit(const SubmitInfo& submitInfo);

        void submitImmediate(CommandList& commandList);

        bool present(Swapchain& swapchain);

        void waitIdle();

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
