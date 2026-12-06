#pragma once

#include <memory>
namespace Engine {
    class Device;

    class Fence {
        friend class Device;

    public:
        struct FenceInfo {
            Device& device;
            bool signaled = true;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;

    public:
        Fence();

        ~Fence();

        Fence(const Fence&) = delete;
        Fence& operator=(const Fence&) = delete;
        Fence(Fence&&) = delete;
        Fence& operator=(Fence&&) = delete;

        bool createFence(const FenceInfo& fenceInfo);

        void wait();

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
