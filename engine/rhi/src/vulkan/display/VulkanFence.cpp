#include "vulkan/display/VulkanFence.hpp"

#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

#include <device/Device.hpp>
#include <display/Fence.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <memory>

namespace Engine {
    Fence::Fence() = default;

    Fence::~Fence() = default;

    bool Fence::createFence(const FenceInfo& fenceInfo) {
        const Device::Impl* deviceImpl = fenceInfo.device.getImpl();
        auto newImpl = std::make_unique<Impl>();

        newImpl->device = &deviceImpl->device;

        vk::StructureChain<vk::SemaphoreCreateInfo, vk::SemaphoreTypeCreateInfo> createChain{
            {},
            {.semaphoreType = vk::SemaphoreType::eTimeline, .initialValue = fenceInfo.initialValue}
        };

        newImpl->timeline = vk::raii::Semaphore(*newImpl->device, createChain.get<vk::SemaphoreCreateInfo>());

        impl = std::move(newImpl);

        return true;
    }

    void Fence::wait(uint64_t value) {
        vk::Semaphore semaphore = *impl->timeline;

        vk::SemaphoreWaitInfo waitInfo{
            .semaphoreCount = 1,
            .pSemaphores = &semaphore,
            .pValues = &value,
        };

        (void) impl->device->waitSemaphores(waitInfo, UINT64_MAX);
    }

    uint64_t Fence::getCompletedValue() {
        return impl->timeline.getCounterValue();
    }
} // namespace Engine
