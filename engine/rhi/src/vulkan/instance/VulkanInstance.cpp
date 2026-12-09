#include "vulkan/instance/VulkanInstance.hpp"
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_vulkan.h>
#include <Window.hpp>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <device/Device.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <utility>
#include <vector>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include <vulkan/vulkan_to_string.hpp>

namespace Engine {
    namespace {
        constexpr const char* VALIDATION_LAYER = "VK_LAYER_KHRONOS_validation";

        VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                                                       vk::DebugUtilsMessageTypeFlagsEXT type,
                                                       const vk::DebugUtilsMessengerCallbackDataEXT* callbackData,
                                                       void* userData) {
            switch (severity) {
                case vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose:
                    Logger::debug("Validation layer: type {}, msg: {}", vk::to_string(type), callbackData->pMessage);
                    break;
                case vk::DebugUtilsMessageSeverityFlagBitsEXT::eInfo:
                    Logger::info("Validation layer: type {}, msg: {}", vk::to_string(type), callbackData->pMessage);
                    break;
                case vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning:
                    Logger::warn("Validation layer: type {}, msg: {}", vk::to_string(type), callbackData->pMessage);
                    break;
                case vk::DebugUtilsMessageSeverityFlagBitsEXT::eError:
                    Logger::error("Validation layer: type {}, msg: {}", vk::to_string(type), callbackData->pMessage);
                    break;
            }

            return vk::False;
        }

        bool hasLayer(const std::vector<vk::LayerProperties>& layers, const char* name) {
            return std::any_of(layers.begin(), layers.end(),
                               [name](const vk::LayerProperties& layer) { return strcmp(layer.layerName, name) == 0; });
        }

        bool hasExtension(const std::vector<vk::ExtensionProperties>& extensions, const char* name) {
            return std::any_of(extensions.begin(), extensions.end(), [name](const vk::ExtensionProperties& extension) {
                return strcmp(extension.extensionName, name) == 0;
            });
        }

        bool createWindowSurface(Window& window, vk::raii::Instance& instance, vk::raii::SurfaceKHR& surface) {
            VkSurfaceKHR _surface;

            if (!SDL_Vulkan_CreateSurface(window.getWindow(), *instance, nullptr, &_surface)) {
                Logger::error("Failed to create window surface");
                return false;
            }

            surface = vk::raii::SurfaceKHR(instance, _surface);
            return true;
        }
    } // namespace

    Instance::Instance() = default;

    Instance::~Instance() = default;

    /**
     * @brief Creates Vulkan instance
     *
     * @param instanceInfo Create info for Vulkan instance
     *
     * @return False on failure
     */
    bool Instance::createInstance(const InstanceInfo& instanceInfo) {
        try {
            auto newImpl = std::make_unique<Impl>();

            const auto availableLayers = newImpl->context.enumerateInstanceLayerProperties();
            const auto availableExtensions = newImpl->context.enumerateInstanceExtensionProperties(nullptr);

            Uint32 sdlExtensionCount = 0;
            const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount);

            if (!sdlExtensions) {
                Logger::error("Failed to get SDL instance extensions (is SDL initialized?)");
                return false;
            }

            std::vector<const char*> enabledExtensions(sdlExtensions, sdlExtensions + sdlExtensionCount);

            for (const char* extension:
                 {vk::KHRGetSurfaceCapabilities2ExtensionName, vk::KHRSurfaceMaintenance1ExtensionName}) {
                if (std::ranges::none_of(enabledExtensions,
                                         [extension](const char* e) { return strcmp(e, extension) == 0; }))
                    enabledExtensions.push_back(extension);
            }

            for (const char* extensionName: enabledExtensions) {
                if (!hasExtension(availableExtensions, extensionName)) {
                    Logger::error("Extension {} is not supported", extensionName);
                    return false;
                }
            }

            std::vector<const char*> enabledLayers;
            bool useDebugUtils = false;

            if (instanceInfo.enableValidation) {
                if (hasLayer(availableLayers, VALIDATION_LAYER) &&
                    hasExtension(availableExtensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME)) {
                    enabledLayers.push_back(VALIDATION_LAYER);
                    enabledExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
                    useDebugUtils = true;
                } else
                    Logger::warn("Validation requested, but validation layer is not installed");
            }

            vk::InstanceCreateFlags flags{};

            if (hasExtension(availableExtensions, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {
                enabledExtensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
                flags |= vk::InstanceCreateFlagBits::eEnumeratePortabilityKHR;
            }

            if (hasExtension(availableExtensions, VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME)) {
                enabledExtensions.push_back(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME);
                newImpl->hasSwapchainColorSpace = true;
            } else
                Logger::warn("Swapchain colorspace extension not available; wide-gamut formats disabled");

            vk::ApplicationInfo applicationInfo{
                    .pApplicationName = instanceInfo.applicationName,
                    .applicationVersion =
                            VK_MAKE_VERSION(instanceInfo.applicationVersionMajor, instanceInfo.applicationVersionMinor,
                                            instanceInfo.applicationVersionPatch),
                    .pEngineName = "Blu Engine",
                    .engineVersion = VK_MAKE_VERSION(ENGINE_VERSION_MAJOR, ENGINE_VERSION_MINOR, ENGINE_VERSION_PATCH),
                    .apiVersion = vk::ApiVersion14};

            vk::DebugUtilsMessengerCreateInfoEXT debugCreateInfo{
                    .messageSeverity = vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                                       vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
                    .messageType = vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
                                   vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation |
                                   vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance,
                    .pfnUserCallback = &debugCallback,
            };

            vk::InstanceCreateInfo createInfo{
                    .pNext = useDebugUtils ? &debugCreateInfo : nullptr,
                    .flags = flags,
                    .pApplicationInfo = &applicationInfo,
                    .enabledLayerCount = static_cast<uint32_t>(enabledLayers.size()),
                    .ppEnabledLayerNames = enabledLayers.data(),
                    .enabledExtensionCount = static_cast<uint32_t>(enabledExtensions.size()),
                    .ppEnabledExtensionNames = enabledExtensions.data(),
            };

            newImpl->instance = vk::raii::Instance(newImpl->context, createInfo);

            bool result = createWindowSurface(instanceInfo.window, newImpl->instance, newImpl->surface);

            if (!result)
                return false;

            if (useDebugUtils)
                newImpl->debugMessenger = vk::raii::DebugUtilsMessengerEXT(newImpl->instance, debugCreateInfo);

            impl = std::move(newImpl);

            return true;
        } catch (const vk::SystemError& error) {
            Logger::error("{}", error.what());
            return false;
        }
    }
} // namespace Engine
