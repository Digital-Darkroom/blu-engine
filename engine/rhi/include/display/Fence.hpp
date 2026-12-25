#pragma once

#include <cstdint>
#include <memory>
namespace Engine {
    class Device;

    class Fence {
        friend class Device;

      public:
        struct FenceInfo {
            Device& device;
            uint64_t initialValue;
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

        void wait(uint64_t value);

        uint64_t getCompletedValue();

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
