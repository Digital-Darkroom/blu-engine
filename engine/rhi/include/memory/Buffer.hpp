#pragma once

#include <device/Device.hpp>

#include <cstdint>
#include <memory>

namespace Engine {
    class Buffer {
      public:
        enum class BufferUsage : uint32_t {
            NONE = 0,
            VERTEX = 1 << 0,
            INDEX = 1 << 1,
            UNIFORM = 1 << 2,
            STORAGE = 1 << 3,
            TRANSFER_SRC = 1 << 4,
            TRANSFER_DST = 1 << 5,
        };

        enum class MemoryUsage {
            GPU_ONLY,
            CPU_TO_GPU,
            GPU_TO_CPU,
        };

        struct BufferInfo {
            uint64_t size = 0;
            BufferUsage usage = BufferUsage::NONE;
            MemoryUsage memoryUsage = MemoryUsage::GPU_ONLY;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        Buffer();

        ~Buffer();

        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;
        Buffer(Buffer&&) = delete;
        Buffer& operator=(Buffer&&) = delete;

        bool createBuffer(Device& device, const BufferInfo& info);

        void write(const void* data);

        void* map();

        void unmap();

        uint64_t getSize() const;

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };

    inline constexpr Buffer::BufferUsage operator|(Buffer::BufferUsage a, Buffer::BufferUsage b) {
        return static_cast<Buffer::BufferUsage>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
    }

    inline constexpr Buffer::BufferUsage operator&(Buffer::BufferUsage a, Buffer::BufferUsage b) {
        return static_cast<Buffer::BufferUsage>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
    }
} // namespace Engine
