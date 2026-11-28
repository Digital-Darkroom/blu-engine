#pragma once

#include <memory>

namespace Engine {
    class Device;
    class Window;
    class Instance;

    class Swapchain {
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

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
