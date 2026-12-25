#pragma once

#include <format/TextureFormat.hpp>

#include <cstdint>
#include <memory>
#include <optional>

namespace Engine {
    class Device;
    class Window;
    class Instance;
    class Semaphore;

    class Swapchain {
        friend class CommandList;
        friend class Device;

      public:
        struct SwapchainInfo {
            Device& device;
            Instance& instance;
            Window& window;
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

        void recreateSwapchain(const SwapchainInfo& swapchainInfo);

        void cleanUp();

        std::optional<uint32_t> acquireNextImage();

        uint32_t getImageCount();

        TextureFormat getTextureFormat();

        std::tuple<uint32_t, uint32_t> getExtent();

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
