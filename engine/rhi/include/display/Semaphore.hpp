#pragma once

#include <memory>
namespace Engine {
    class Device;

    class Semaphore {
        friend class Device;

    public:
        struct SemaphoreInfo {
            Device& device;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        Semaphore();

        ~Semaphore();

        Semaphore(const Semaphore&) = delete;
        Semaphore& operator=(const Semaphore&) = delete;
        Semaphore(Semaphore&&) = delete;
        Semaphore& operator=(Semaphore&&) = delete;

        bool createSemaphore(const SemaphoreInfo& semaphoreInfo);

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
