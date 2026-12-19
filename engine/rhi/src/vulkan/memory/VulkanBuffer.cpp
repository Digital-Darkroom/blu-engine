#include "vulkan/memory/VulkanBuffer.hpp"
#include <cstdint>
#include <cstring>
#include <device/Device.hpp>
#include <memory/Buffer.hpp>
#include <memory>
#include <vulkan/vulkan_core.h>
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    namespace {
        constexpr bool hasFlag(Buffer::BufferUsage flags, Buffer::BufferUsage bit) {
            return (static_cast<uint32_t>(flags) & static_cast<uint32_t>(bit)) != 0;
        }
    } // namespace

    Buffer::Buffer() = default;

    Buffer::~Buffer() {
        unmap();
        vmaDestroyBuffer(impl->allocator, impl->buffer, impl->allocation);
    }

    /**
     * @brief Creates buffer
     *
     * @param device Device
     * @param info Buffer create info
     * @return False on failure
     */
    bool Buffer::createBuffer(Device& device, const BufferInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        newImpl->allocator = device.getImpl()->allocator;
        newImpl->size = info.size;
        newImpl->usage = info.memoryUsage;

        VkBufferCreateInfo createInfo{.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
                                      .size = info.size,
                                      .usage =
                                              [&info]() {
                                                  VkBufferUsageFlags usage = 0;

                                                  if (hasFlag(info.usage, BufferUsage::VERTEX))
                                                      usage |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

                                                  if (hasFlag(info.usage, BufferUsage::INDEX))
                                                      usage |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

                                                  if (hasFlag(info.usage, BufferUsage::UNIFORM))
                                                      usage |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;

                                                  if (hasFlag(info.usage, BufferUsage::STORAGE))
                                                      usage |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;

                                                  if (hasFlag(info.usage, BufferUsage::TRANSFER_SRC))
                                                      usage |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

                                                  if (hasFlag(info.usage, BufferUsage::TRANSFER_DST))
                                                      usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;

                                                  return usage;
                                              }(),
                                      .sharingMode = VK_SHARING_MODE_EXCLUSIVE};

        VmaAllocationCreateInfo vmaInfo{.flags = [&info]() -> VmaAllocationCreateFlags {
                                            switch (info.memoryUsage) {
                                                case MemoryUsage::GPU_ONLY:
                                                    return 0;
                                                case MemoryUsage::CPU_TO_GPU:
                                                    return VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
                                                case MemoryUsage::GPU_TO_CPU:
                                                    return VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
                                            }
                                        }(),
                                        .usage = VMA_MEMORY_USAGE_AUTO};

        VkResult result = vmaCreateBuffer(newImpl->allocator, &createInfo, &vmaInfo, &newImpl->buffer,
                                          &newImpl->allocation, nullptr);

        impl = std::move(newImpl);

        return result == VK_SUCCESS;
    }

    /**
     * @brief Maps buffer memory
     *
     * @note If GPU ONLY mem usage it'll always return a nullptr
     *
     * @return Pointer to mapped memory
     */
    void* Buffer::map() {
        if (impl->usage == MemoryUsage::GPU_ONLY)
            return nullptr;

        if (!impl->mappedMemory)
            vmaMapMemory(impl->allocator, impl->allocation, &impl->mappedMemory);

        return impl->mappedMemory;
    }

    /**
     * @brief Unmaps memory
     *
     * @note If GPU ONLY mem usage it'll return
     */
    void Buffer::unmap() {
        if (impl->usage == MemoryUsage::GPU_ONLY)
            return;

        if (impl->mappedMemory) {
            vmaUnmapMemory(impl->allocator, impl->allocation);
            impl->mappedMemory = nullptr;
        }
    }

    /**
     * @brief Writes data to buffer
     *
     * @note To upload data to GPU ONLY buffer use CommandList::copyBuffer
     *
     * @param data Data to upload
     */
    void Buffer::write(const void* data) {
        void* dst = map();
        memcpy(dst, data, impl->size);
        unmap();
    }

    uint64_t Buffer::getSize() const { return impl->size; }
} // namespace Engine
