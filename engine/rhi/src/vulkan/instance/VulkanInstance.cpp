#include <instance/Instance.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

namespace Engine {
    struct Instance::Impl {
        vk::raii::Context context;
        vk::raii::Instance instace = nullptr;
    };

    Instance::Instance() = default;

    Instance::~Instance() = default;

    /**
     * @brief Creates Vulkan instance
     *
     * @param instanceInfo Create info for Vulkan instance
     */
    void Instance::createInstance(const InstanceInfo& instanceInfo) {
        impl = std::make_unique<Impl>();

        vk::ApplicationInfo applicationInfo{
                .pApplicationName = instanceInfo.applicationName,
                .applicationVersion =
                        VK_MAKE_VERSION(instanceInfo.applicationVersionMajor, instanceInfo.applicationVersionMinor,
                                        instanceInfo.applicationVersionPatch),
                .pEngineName = "Blu Engine",
                .engineVersion = VK_MAKE_VERSION(ENGINE_VERSION_MAJOR, ENGINE_VERSION_MINOR, ENGINE_VERSION_PATCH),
                .apiVersion = vk::ApiVersion14};

        vk::InstanceCreateInfo createInfo{.pApplicationInfo = &applicationInfo};

        impl->instace = vk::raii::Instance(impl->context, createInfo);
    }
} // namespace Engine
