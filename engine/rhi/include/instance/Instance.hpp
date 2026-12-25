#pragma once

#include <display/Swapchain.hpp>

#include <cstdint>
#include <memory>

namespace Engine {
    class Window;
    class Instance {
        friend class Device;
        friend class Swapchain;

      public:
        struct InstanceInfo {
            Window& window;
            const char* applicationName = "Blu Engine";
            uint32_t applicationVersionMajor = 1;
            uint32_t applicationVersionMinor = 0;
            uint32_t applicationVersionPatch = 0;
#ifndef NDEBUG
            bool enableValidation = true;
#else
            bool enableValidation = false;
#endif
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        Instance();

        ~Instance();

        Instance(const Instance&) = delete;
        Instance& operator=(const Instance&) = delete;
        Instance(Instance&&) = delete;
        Instance& operator=(Instance&&) = delete;

        bool createInstance(const InstanceInfo& instanceInfo);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
