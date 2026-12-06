#include "vulkan/display/VulkanFence.hpp"
#include <cstdint>
#include <device/Device.hpp>
#include <display/Fence.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"

namespace Engine {
    Fence::Fence() = default;

    Fence::~Fence() = default;

    bool Fence::createFence(const FenceInfo& fenceInfo) {
        const Device::Impl* deviceImpl = fenceInfo.device.getImpl();
        auto newImpl = std::make_unique<Impl>();

        newImpl->device = const_cast<vk::raii::Device*>(&deviceImpl->device);

        vk::FenceCreateInfo fenceCreateInfo{
                .flags = fenceInfo.signaled ? vk::FenceCreateFlagBits::eSignaled : vk::FenceCreateFlags{},
        };

        newImpl->fence = vk::raii::Fence(*newImpl->device, fenceCreateInfo);

        impl = std::move(newImpl);

        return true;
    }

    void Fence::wait() { (void) impl->device->waitForFences(*impl->fence, vk::True, UINT64_MAX); }

} // namespace Engine
