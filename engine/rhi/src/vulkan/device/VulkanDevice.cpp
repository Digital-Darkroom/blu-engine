#include "vulkan/device/VulkanDevice.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <device/Device.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <map>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "command/CommandList.hpp"
#include "display/Semaphore.hpp"
#include "display/Swapchain.hpp"
#include "vulkan/command/VulkanCommandList.hpp"
#include "vulkan/display/VulkanFence.hpp"
#include "vulkan/display/VulkanSemaphore.hpp"
#include "vulkan/display/VulkanSwapchain.hpp"
#include "vulkan/instance/VulkanInstance.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    namespace {
        bool hasExtension(const vk::raii::PhysicalDevice& device, const char* name) {
            const auto availableExtensions = device.enumerateDeviceExtensionProperties();

            return std::ranges::any_of(availableExtensions, [name](const vk::ExtensionProperties& extensionProperties) {
                return strcmp(extensionProperties.extensionName, name) == 0;
            });
        }

        bool isSuitable(vk::raii::PhysicalDevice const& device) {
            bool supportsVulkan1_4 = device.getProperties().apiVersion >= vk::ApiVersion14;

            auto queueFamilies = device.getQueueFamilyProperties();

            bool supportsGraphics = std::ranges::any_of(queueFamilies, [](auto const& queueFamilyProperty) {
                return !!(queueFamilyProperty.queueFlags & vk::QueueFlagBits::eGraphics);
            });

            std::vector<const char*> requiredDeviceExtensions = {vk::KHRSwapchainExtensionName,
                                                                 vk::KHRSwapchainMaintenance1ExtensionName};

            bool supportsAllRequiredExtensions =
                    std::ranges::all_of(requiredDeviceExtensions, [&device](auto const& requiredDeviceExtension) {
                        return hasExtension(device, requiredDeviceExtension);
                    });

            auto features =
                    device.template getFeatures2<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                                                 vk::PhysicalDeviceVulkan12Features, vk::PhysicalDeviceVulkan13Features,
                                                 vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
                                                 vk::PhysicalDeviceSwapchainMaintenance1FeaturesKHR>();
            bool supportsRequiredFeatures =
                    features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
                    features.template get<vk::PhysicalDeviceVulkan12Features>().timelineSemaphore &&
                    features.template get<vk::PhysicalDeviceVulkan13Features>().synchronization2 &&
                    features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
                    features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState &&
                    features.template get<vk::PhysicalDeviceSwapchainMaintenance1FeaturesKHR>().swapchainMaintenance1;

            return supportsVulkan1_4 && supportsGraphics && supportsAllRequiredExtensions && supportsRequiredFeatures;
        }
    } // namespace

    Device::Device() = default;

    Device::~Device() = default;

    /**
     * @brief Picks physical device and creates logical device
     *
     * @return False on failure
     */
    bool Device::createDevice(const DeviceInfo& deviceInfo) {
        const Instance::Impl* instanceImpl = deviceInfo.instance.getImpl();

        auto physicalDevices = instanceImpl->instance.enumeratePhysicalDevices();

        if (physicalDevices.empty()) {
            Logger::error("No devices found");
            return false;
        }

        std::multimap<double, vk::raii::PhysicalDevice> candidates;

        for (auto device: physicalDevices) {
            if (!isSuitable(device))
                continue;

            auto deviceProperties = device.getProperties();
            auto deviceFeatures = device.getFeatures();
            auto memoryProperties = device.getMemoryProperties();

            // TODO add feature checks

            double score = 0;

            switch (deviceProperties.deviceType) {
                case vk::PhysicalDeviceType::eDiscreteGpu:
                    score += 3072;
                    break;
                case vk::PhysicalDeviceType::eIntegratedGpu:
                    score += 2048;
                    break;
                case vk::PhysicalDeviceType::eVirtualGpu:
                    score += 1024;
                    break;
                default:
                    break;
            }

            uint64_t localMemory = 0;

            for (uint32_t i = 0; i < memoryProperties.memoryHeapCount; i++) {
                if (memoryProperties.memoryHeaps[i].flags & vk::MemoryHeapFlagBits::eDeviceLocal)
                    localMemory += memoryProperties.memoryHeaps[i].size;
            }

            score += std::min<double>((double) localMemory / (1024 * 1024 * 1024), 1024);

            Logger::debug("Name: {}, score: {}", std::string(deviceProperties.deviceName.data()), score);

            candidates.insert(std::make_pair(score, device));
        }

        if (!candidates.empty()) {
            try {
                auto deviceImpl = std::make_unique<Device::Impl>();

                deviceImpl->physicalDevice = candidates.rbegin()->second;

                std::vector<vk::QueueFamilyProperties> queueFamilyProperties =
                        deviceImpl->physicalDevice.getQueueFamilyProperties();

                deviceImpl->queueIndex = ~0;

                for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++) {
                    if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
                        deviceImpl->physicalDevice.getSurfaceSupportKHR(qfpIndex, instanceImpl->surface)) {
                        deviceImpl->queueIndex = qfpIndex;
                        break;
                    }
                }

                if (deviceImpl->queueIndex == ~0) {
                    Logger::error("Couldn't find a graphics or present queue");
                    return false;
                }

                float queuePriority = 1;

                vk::DeviceQueueCreateInfo deviceQueueCreateInfo{.queueFamilyIndex = deviceImpl->queueIndex,
                                                                .queueCount = 1,
                                                                .pQueuePriorities = &queuePriority};

                vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                                   vk::PhysicalDeviceVulkan12Features, vk::PhysicalDeviceVulkan13Features,
                                   vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
                                   vk::PhysicalDeviceSwapchainMaintenance1FeaturesKHR>
                        featureChain = {{},
                                        {.shaderDrawParameters = true},
                                        {.timelineSemaphore = true},
                                        {.synchronization2 = true, .dynamicRendering = true},
                                        {.extendedDynamicState = true},
                                        {.swapchainMaintenance1 = true}};

                std::vector<const char*> requiredDeviceExtension = {vk::KHRSwapchainExtensionName,
                                                                    vk::KHRSwapchainMaintenance1ExtensionName};

                vk::DeviceCreateInfo deviceCreateInfo{.pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
                                                      .queueCreateInfoCount = 1,
                                                      .pQueueCreateInfos = &deviceQueueCreateInfo,
                                                      .enabledExtensionCount =
                                                              static_cast<uint32_t>(requiredDeviceExtension.size()),
                                                      .ppEnabledExtensionNames = requiredDeviceExtension.data()};

                deviceImpl->device = vk::raii::Device(deviceImpl->physicalDevice, deviceCreateInfo);
                deviceImpl->graphicsQueue = vk::raii::Queue(deviceImpl->device, deviceImpl->queueIndex, 0);

                impl = std::move(deviceImpl);

                return true;
            } catch (const vk::SystemError& error) {
                Logger::error("{}", error.what());
                return false;
            }
        } else {
            Logger::error("Failed to find a suitable device");
            return false;
        }
    }

    /**
     * @brief Submits command list to graphics queue
     *
     * @param submitInfo Submit info
     * @return False on failure
     */
    bool Device::submit(const SubmitInfo& submitInfo) {
        const CommandList::Impl* commandListImpl = submitInfo.commandList.getImpl();
        const Semaphore::Impl* waitSemaphoreImpl = submitInfo.waitSemaphore.getImpl();
        const Semaphore::Impl* signalSemaphoreImpl = submitInfo.signalSemaphore.getImpl();
        const Fence::Impl* fenceImpl = submitInfo.fence.getImpl();

        try {
            impl->device.resetFences(*fenceImpl->fence);

            vk::CommandBuffer commandBuffer = *commandListImpl->commandBuffer;
            vk::Semaphore waitSemaphore = *waitSemaphoreImpl->semaphore;
            vk::Semaphore signalSemaphore = *signalSemaphoreImpl->semaphore;

            vk::PipelineStageFlags waitStage = vk::PipelineStageFlagBits::eColorAttachmentOutput;

            vk::SubmitInfo vkSubmitInfo{.waitSemaphoreCount = 1,
                                        .pWaitSemaphores = &waitSemaphore,
                                        .pWaitDstStageMask = &waitStage,
                                        .commandBufferCount = 1,
                                        .pCommandBuffers = &commandBuffer,
                                        .signalSemaphoreCount = 1,
                                        .pSignalSemaphores = &signalSemaphore};

            impl->graphicsQueue.submit(vkSubmitInfo, *fenceImpl->fence); // pass in flight fence
            return true;
        } catch (const vk::SystemError& error) {
            Logger::error("{}", error.what());
            return false;
        }
    }

    /**
     * @brief Presents acquired swapchain image
     *
     * @param presentInfo Present info
     * @return False on failure
     */
    bool Device::present(const PresentInfo& presentInfo) {
        const Swapchain::Impl* swapchainImpl = presentInfo.swapchain.getImpl();
        const Semaphore::Impl* semaphoreImpl = presentInfo.waitSemaphore.getImpl();

        try {
            vk::SwapchainKHR swapchain = *swapchainImpl->swapchain;
            vk::Semaphore waitSemaphore = *semaphoreImpl->semaphore;

            vk::PresentInfoKHR presentInfoKHR{.waitSemaphoreCount = 1,
                                              .pWaitSemaphores = &waitSemaphore,
                                              .swapchainCount = 1,
                                              .pSwapchains = &swapchain,
                                              .pImageIndices = &presentInfo.imageIndex};

            const vk::Result result = impl->graphicsQueue.presentKHR(presentInfoKHR);

            return result == vk::Result::eSuboptimalKHR || result == vk::Result::eSuccess;
        } catch (const vk::SystemError& error) {
            Logger::error("{}", error.what());
            return false;
        }
    }

    /**
     * @brief Blocks until all submitted work is done
     */
    void Device::waitIdle() { impl->device.waitIdle(); }
} // namespace Engine
