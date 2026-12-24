#include "vulkan/device/VulkanDevice.hpp"
#include <algorithm>
#include <array>
#include <command/CommandList.hpp>
#include <cstdint>
#include <cstring>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <map>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/VulkanUtils.hpp"
#include "vulkan/command/VulkanCommandList.hpp"
#include "vulkan/display/VulkanFence.hpp"
#include "vulkan/display/VulkanSwapchain.hpp"
#include "vulkan/instance/VulkanInstance.hpp"
#include "vulkan/vulkan.hpp"
#define VMA_IMPLEMENTATION
#ifndef NDEBUG
// log all mem allocations of vma allocator
#define VMA_DEBUG_LOG(format, ...)                                                                                     \
    do {                                                                                                               \
        Engine::Logger::trace("VMA: " format, ##__VA_ARGS__);                                                          \
    } while (0)
#endif
#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
#include <vk_mem_alloc.h>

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
                    // features.template get<vk::PhysicalDeviceFeatures2>().features.fillModeNonSolid &&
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

    Device::~Device() { vmaDestroyAllocator(impl->allocator); }

    /**
     * @brief Picks physical device and creates logical device
     *
     * @return False on failure
     */
    bool Device::createDevice(Instance& instance) {
        const Instance::Impl* instanceImpl = instance.getImpl();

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

            vk::DeviceQueueCreateInfo deviceQueueCreateInfo{
                    .queueFamilyIndex = deviceImpl->queueIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};

            vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                               vk::PhysicalDeviceVulkan12Features, vk::PhysicalDeviceVulkan13Features,
                               vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
                               vk::PhysicalDeviceSwapchainMaintenance1FeaturesKHR>
                    featureChain = {{.features = {.fillModeNonSolid = false}},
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

            VK_TRY(deviceImpl->device = vk::raii::Device(deviceImpl->physicalDevice, deviceCreateInfo));
            VK_TRY(deviceImpl->graphicsQueue = vk::raii::Queue(deviceImpl->device, deviceImpl->queueIndex, 0));

            std::array poolSizes{
                    vk::DescriptorPoolSize{.type = vk::DescriptorType::eUniformBuffer, .descriptorCount = 1000},
                    vk::DescriptorPoolSize{.type = vk::DescriptorType::eStorageBuffer, .descriptorCount = 1000},
                    vk::DescriptorPoolSize{.type = vk::DescriptorType::eSampledImage, .descriptorCount = 1000},
                    vk::DescriptorPoolSize{.type = vk::DescriptorType::eSampler, .descriptorCount = 1000},
            };

            vk::DescriptorPoolCreateInfo poolInfo{.flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
                                                  .maxSets = 1000,
                                                  .poolSizeCount = poolSizes.size(),
                                                  .pPoolSizes = poolSizes.data()};

            deviceImpl->descriptorPool = vk::raii::DescriptorPool(deviceImpl->device, poolInfo);

            // Resolve vulkan functions at runtime for android
            VmaVulkanFunctions vulkanFunctions{.vkGetInstanceProcAddr = &vkGetInstanceProcAddr,
                                               .vkGetDeviceProcAddr = &vkGetDeviceProcAddr};

            VmaAllocatorCreateInfo createInfo{.physicalDevice = *deviceImpl->physicalDevice,
                                              .device = *deviceImpl->device,
                                              .pVulkanFunctions = &vulkanFunctions,
                                              .instance = *instanceImpl->instance,
                                              .vulkanApiVersion = vk::ApiVersion14};

            if (vmaCreateAllocator(&createInfo, &deviceImpl->allocator) != VK_SUCCESS)
                return false;

            impl = std::move(deviceImpl);

            return true;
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
        const Fence::Impl* fenceImpl = submitInfo.fence.getImpl();
        Swapchain::Impl* swapchainImpl = submitInfo.presentTarget.getImpl();

        vk::SemaphoreSubmitInfo waitInfo{
                .semaphore = *swapchainImpl->acquireSemaphores[swapchainImpl->acquireIndex],
                .stageMask = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        };

        std::array<vk::SemaphoreSubmitInfo, 2> signalInfos{{
                {
                        .semaphore = *swapchainImpl->presentSemaphores[swapchainImpl->currentImageIndex],
                        .stageMask = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                },
                {
                        .semaphore = *fenceImpl->timeline,
                        .value = submitInfo.fenceValue,
                        .stageMask = vk::PipelineStageFlagBits2::eAllCommands,
                },
        }};

        vk::CommandBufferSubmitInfo cmdInfo{
                .commandBuffer = *commandListImpl->commandBuffer,
        };

        vk::SubmitInfo2 vkSubmitInfo{
                .waitSemaphoreInfoCount = 1,
                .pWaitSemaphoreInfos = &waitInfo,
                .commandBufferInfoCount = 1,
                .pCommandBufferInfos = &cmdInfo,
                .signalSemaphoreInfoCount = static_cast<uint32_t>(signalInfos.size()),
                .pSignalSemaphoreInfos = signalInfos.data(),
        };

        VK_TRY(impl->graphicsQueue.submit2(vkSubmitInfo, nullptr)); // pass in flight fence

        swapchainImpl->acquireIndex = (swapchainImpl->acquireIndex + 1) % swapchainImpl->acquireSemaphores.size();

        return true;
    }

    /**
     * @brief Submits with no render target
     *
     * @note Add waitIdle() after call because no fence
     * @note Do not use for rendering
     *
     * @param commandList Target command list
     */
    void Device::submitImmediate(CommandList& commandList) {
        vk::SubmitInfo submitInfo{
                .commandBufferCount = 1,
                .pCommandBuffers = &*commandList.getImpl()->commandBuffer,
        };

        impl->graphicsQueue.submit(submitInfo, nullptr);
    }

    /**
     * @brief Presents acquired swapchain image
     *
     * @param presentInfo Present info
     * @return False on failure
     */
    bool Device::present(Swapchain& swapchain) {
        const Swapchain::Impl* swapchainImpl = swapchain.getImpl();

        vk::SwapchainKHR vkSwapchain = *swapchainImpl->swapchain;
        vk::Semaphore waitSemaphore = *swapchainImpl->presentSemaphores[swapchainImpl->currentImageIndex];

        vk::PresentInfoKHR presentInfoKHR{.waitSemaphoreCount = 1,
                                          .pWaitSemaphores = &waitSemaphore,
                                          .swapchainCount = 1,
                                          .pSwapchains = &vkSwapchain,
                                          .pImageIndices = &swapchainImpl->currentImageIndex};

        vk::Result result{};

        VK_TRY(result = impl->graphicsQueue.presentKHR(presentInfoKHR));

        return result == vk::Result::eSuboptimalKHR || result == vk::Result::eSuccess;
    }

    /**
     * @brief Blocks until all submitted work is done
     */
    void Device::waitIdle() { impl->device.waitIdle(); }
} // namespace Engine
