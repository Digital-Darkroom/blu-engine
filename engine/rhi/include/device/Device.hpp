#pragma once

#include <display/Swapchain.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    class Device {
        friend class Swapchain;

    public:
        struct DeviceInfo {
            Instance& instance;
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

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
