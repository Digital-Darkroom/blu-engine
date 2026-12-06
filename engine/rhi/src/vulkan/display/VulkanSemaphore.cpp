#include "vulkan/display/VulkanSemaphore.hpp"
#include <device/Device.hpp>
#include <display/Semaphore.hpp>
#include <memory>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    Semaphore::Semaphore() = default;

    Semaphore::~Semaphore() = default;

    /**
     * @brief Creates Vulkan semaphore
     *
     * @param semaphoreInfo Semaphore create info
     * @return False on failure
     */
    bool Semaphore::createSemaphore(const SemaphoreInfo& semaphoreInfo) {
        const Device::Impl* deviceImpl = semaphoreInfo.device.getImpl();

        auto newImpl = std::make_unique<Impl>();

        newImpl->semaphore = vk::raii::Semaphore(deviceImpl->device, vk::SemaphoreCreateInfo{});

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
