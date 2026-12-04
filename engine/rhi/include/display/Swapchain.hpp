#pragma once

#include <command/CommandList.hpp>
#include <memory>

namespace Engine {
    class Device;
    class Window;
    class Instance;

    class Swapchain {
        friend class CommandList;
        friend class Device;

    public:
        struct SwapchainInfo {
            Device& device;
            Instance& instance;
            Window& window;
            bool vsync = false;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        Swapchain();

        ~Swapchain();

        Swapchain(const Swapchain&) = delete;
        Swapchain& operator=(const Swapchain&) = delete;
        Swapchain(Swapchain&&) = delete;
        Swapchain& operator=(Swapchain&&) = delete;

        bool createSwapchain(const SwapchainInfo& swapchainInfo);

        uint32_t acquireNextImage();

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
