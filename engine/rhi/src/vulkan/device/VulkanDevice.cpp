#include "vulkan/device/VulkanDevice.hpp"
#include <Logger.hpp>
#include <cstdint>
#include <device/Device.hpp>
#include <instance/Instance.hpp>
#include <map>
#include <memory>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/instance/VulkanInstance.hpp"

namespace Engine {
    namespace {
        bool isSuitable(vk::raii::PhysicalDevice const& device) {
            bool supportsVulkan1_4 = device.getProperties().apiVersion >= vk::ApiVersion14;

            auto queueFamilies = device.getQueueFamilyProperties();

            bool supportsGraphics = std::ranges::any_of(queueFamilies, [](auto const& queueFamilyProperty) {
                return !!(queueFamilyProperty.queueFlags & vk::QueueFlagBits::eGraphics);
            });

            std::vector<const char*> requiredDeviceExtensions = {vk::KHRSwapchainExtensionName};

            auto availableExtensions = device.enumerateDeviceExtensionProperties();

            bool supportsAllRequiredExtensions = std::ranges::all_of(
                    requiredDeviceExtensions, [&availableExtensions](auto const& requiredDeviceExtension) {
                        return std::ranges::any_of(
                                availableExtensions, [requiredDeviceExtension](auto const& availableDeviceExtension) {
                                    return strcmp(availableDeviceExtension.extensionName, requiredDeviceExtension) == 0;
                                });
                    });

            auto features =
                    device.template getFeatures2<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                                                 vk::PhysicalDeviceVulkan13Features,
                                                 vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
            bool supportsRequiredFeatures =
                    features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
                    features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
                    features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;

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

        std::multimap<uint32_t, vk::raii::PhysicalDevice> candidates;

        for (auto device: physicalDevices) {
            if (!isSuitable(device))
                continue;

            auto deviceProperties = device.getProperties();
            auto deviceFeatures = device.getFeatures();
            auto memoryProperties = device.getMemoryProperties();

            // TODO add feature checks

            uint64_t score = 0;

            if (deviceProperties.deviceType == vk::PhysicalDeviceType::eDiscreteGpu)
                score += 1000;

            uint64_t localMemory = 0;

            for (uint32_t i = 0; i < memoryProperties.memoryHeapCount; i++) {
                if (memoryProperties.memoryHeaps[i].flags & vk::MemoryHeapFlagBits::eDeviceLocal)
                    localMemory += memoryProperties.memoryHeaps[i].size;
            }

            score += localMemory / (1024 * 1024 * 1024) * 1000;

            Logger::debug("Name: {}, score: {}", deviceProperties.deviceName, score);

            candidates.insert(std::make_pair(score, device));
        }

        if (!candidates.empty() && candidates.rbegin()->first > 0) {
            try {
                auto deviceImpl = std::make_unique<Device::Impl>();

                deviceImpl->physicalDevice = candidates.rbegin()->second;

                std::vector<vk::QueueFamilyProperties> queueFamilyProperties =
                        deviceImpl->physicalDevice.getQueueFamilyProperties();

                uint32_t queueIndex = ~0;

                for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++) {
                    if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
                        deviceImpl->physicalDevice.getSurfaceSupportKHR(qfpIndex, instanceImpl->surface)) {
                        queueIndex = qfpIndex;
                        break;
                    }
                }

                if (queueIndex == ~0) {
                    Logger::error("Couldn't find a graphics or present queue");
                    return false;
                }

                float queuePriority = 1;

                vk::DeviceQueueCreateInfo deviceQueueCreateInfo{
                        .queueFamilyIndex = queueIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};

                vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                                   vk::PhysicalDeviceVulkan13Features,
                                   vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
                        featureChain = {{},
                                        {.shaderDrawParameters = true},
                                        {.dynamicRendering = true},
                                        {.extendedDynamicState = true}};

                std::vector<const char*> requiredDeviceExtension = {vk::KHRSwapchainExtensionName};

                vk::DeviceCreateInfo deviceCreateInfo{.pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
                                                      .queueCreateInfoCount = 1,
                                                      .pQueueCreateInfos = &deviceQueueCreateInfo,
                                                      .enabledExtensionCount =
                                                              static_cast<uint32_t>(requiredDeviceExtension.size()),
                                                      .ppEnabledExtensionNames = requiredDeviceExtension.data()};

                deviceImpl->device = vk::raii::Device(deviceImpl->physicalDevice, deviceCreateInfo);
                deviceImpl->graphicsQueue = vk::raii::Queue(deviceImpl->device, queueIndex, 0);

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
} // namespace Engine
