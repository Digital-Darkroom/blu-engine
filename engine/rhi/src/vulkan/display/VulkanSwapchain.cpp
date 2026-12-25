#include "vulkan/display/VulkanSwapchain.hpp"

#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/format/VulkanTextureFormat.hpp"
#include "vulkan/instance/VulkanInstance.hpp"

#include <SDL3/SDL_video.h>
#include <console/CVar.hpp>
#include <console/CVarRegistry.hpp>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <format/TextureFormat.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include <window/Window.hpp>

#include <cstdint>
#include <optional>
#include <tuple>
#include <vector>

namespace Engine {
    namespace {
        vk::SurfaceFormatKHR
        chooseSurfaceFormat(bool hasSwapchainColorSpace, const std::vector<vk::SurfaceFormatKHR>& availableFormats) {
            auto pick = [&](vk::Format format, vk::ColorSpaceKHR colorSpaceKhr) {
                for (const auto& f : availableFormats) {
                    if (f.format == format && f.colorSpace == colorSpaceKhr) {
                        return std::optional<vk::SurfaceFormatKHR>(f);
                    }
                }

                return std::optional<vk::SurfaceFormatKHR>();
            };

            if (hasSwapchainColorSpace) {
                if (auto f = pick(vk::Format::eR16G16B16A16Sfloat, vk::ColorSpaceKHR::eBt2020LinearEXT)) {
                    return *f;
                }

                if (auto f = pick(vk::Format::eA2B10G10R10UnormPack32, vk::ColorSpaceKHR::eHdr10St2084EXT)) {
                    return *f;
                }

                if (auto f = pick(vk::Format::eA2B10G10R10UnormPack32, vk::ColorSpaceKHR::eHdr10HlgEXT)) {
                    return *f;
                }

                if (auto f = pick(vk::Format::eA2B10G10R10UnormPack32, vk::ColorSpaceKHR::eDisplayP3NonlinearEXT)) {
                    return *f;
                }
            }

            if (auto f = pick(vk::Format::eB8G8R8A8Unorm, vk::ColorSpaceKHR::eSrgbNonlinear)) {
                return *f;
            }

            Logger::warn("No preferable surface format found");
            return availableFormats.front();
        }

        vk::PresentModeKHR choosePresentMode(bool vsync, const std::vector<vk::PresentModeKHR>& availablePresentMode) {
            if (vsync) {
                return vk::PresentModeKHR::eFifo;
            }

            if (std::ranges::find(availablePresentMode, vk::PresentModeKHR::eMailbox) != availablePresentMode.end()) {
                return vk::PresentModeKHR::eMailbox;
            }

            if (std::ranges::find(availablePresentMode, vk::PresentModeKHR::eImmediate) != availablePresentMode.end()) {
                return vk::PresentModeKHR::eImmediate;
            }

            return vk::PresentModeKHR::eFifo;
        }

        vk::Extent2D chooseSurfaceExtent(Window& window, const vk::SurfaceCapabilitiesKHR& capabilities) {
            if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
                return capabilities.currentExtent;
            }

            int width, height;

            SDL_GetWindowSizeInPixels(window.getWindow(), &width, &height);

            return {
                std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
                std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
            };
        }

        uint32_t chooseMinImageCount(const vk::SurfaceCapabilitiesKHR& surfaceCapabilities) {
            auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);

            if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount)) {
                minImageCount = surfaceCapabilities.maxImageCount;
            }

            return minImageCount;
        }

        void createImageViews(
            const std::vector<vk::Image>& swapchainImages,
            const vk::SurfaceFormatKHR& surfaceFormat,
            std::vector<vk::raii::ImageView>& swapchainImageViews,
            const vk::raii::Device& device
        ) {
            assert(swapchainImageViews.empty());

            vk::ImageViewCreateInfo imageViewCreateInfo{
                .viewType = vk::ImageViewType::e2D,
                .format = surfaceFormat.format,
                .subresourceRange = {.aspectMask = vk::ImageAspectFlagBits::eColor, .levelCount = 1, .layerCount = 1}
            };

            imageViewCreateInfo.components = {
                vk::ComponentSwizzle::eIdentity,
                vk::ComponentSwizzle::eIdentity,
                vk::ComponentSwizzle::eIdentity,
                vk::ComponentSwizzle::eIdentity
            };

            for (auto& image : swapchainImages) {
                imageViewCreateInfo.image = image;
                swapchainImageViews.emplace_back(device, imageViewCreateInfo);
            }
        }
    } // namespace

    Swapchain::Swapchain() = default;

    Swapchain::~Swapchain() = default;

    /**
     * @brief Creates Vulkan swapchain
     *
     * @param swapchainInfo Swapchain create info
     * @return False on failure
     */
    bool Swapchain::createSwapchain(const SwapchainInfo& swapchainInfo) {
        const Device::Impl* deviceImpl = swapchainInfo.device.getImpl();
        const Instance::Impl* instanceImpl = swapchainInfo.instance.getImpl();

        auto newImpl = std::make_unique<Impl>();

        auto surfaceCapabilities = deviceImpl->physicalDevice.getSurfaceCapabilitiesKHR(instanceImpl->surface);

        std::vector<vk::SurfaceFormatKHR> availableFormats =
            deviceImpl->physicalDevice.getSurfaceFormatsKHR(instanceImpl->surface);

        std::vector<vk::PresentModeKHR> availablePresentModes =
            deviceImpl->physicalDevice.getSurfacePresentModesKHR(instanceImpl->surface);

        newImpl->swapchainExtent = chooseSurfaceExtent(swapchainInfo.window, surfaceCapabilities);

        uint32_t minImageCount = chooseMinImageCount(surfaceCapabilities);

        newImpl->swapchainSurfaceFormat = chooseSurfaceFormat(instanceImpl->hasSwapchainColorSpace, availableFormats);

        vk::SwapchainCreateInfoKHR swapChainCreateInfo{
            .surface = instanceImpl->surface,
            .minImageCount = minImageCount,
            .imageFormat = newImpl->swapchainSurfaceFormat.format,
            .imageColorSpace = newImpl->swapchainSurfaceFormat.colorSpace,
            .imageExtent = newImpl->swapchainExtent,
            .imageArrayLayers = 1,
            .imageUsage = vk::ImageUsageFlagBits::eColorAttachment,
            .imageSharingMode = vk::SharingMode::eExclusive,
            .preTransform = surfaceCapabilities.currentTransform,
            .compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque,
            .presentMode = choosePresentMode(
                CVarRegistry::getInstance().getCVarByName<bool>("vsync")->getValue(),
                availablePresentModes
            ),
            .clipped = true,
            .oldSwapchain = nullptr
        };

        newImpl->swapchain = vk::raii::SwapchainKHR(deviceImpl->device, swapChainCreateInfo);
        newImpl->swapchainImages = newImpl->swapchain.getImages();

        createImageViews(
            newImpl->swapchainImages,
            newImpl->swapchainSurfaceFormat,
            newImpl->swapchainImageViews,
            deviceImpl->device
        );

        const size_t acquireCount = std::max<size_t>(3, newImpl->swapchainImages.size());

        newImpl->acquireSemaphores.reserve(acquireCount);

        for (size_t i = 0; i < acquireCount; i++) {
            newImpl->acquireSemaphores.emplace_back(deviceImpl->device, vk::SemaphoreCreateInfo{});
        }

        newImpl->presentSemaphores.reserve(newImpl->swapchainImages.size());

        for (size_t i = 0; i < newImpl->swapchainImages.size(); i++) {
            newImpl->presentSemaphores.emplace_back(deviceImpl->device, vk::SemaphoreCreateInfo{});
        }

        impl = std::move(newImpl);

        return true;
    }

    void Swapchain::recreateSwapchain(const SwapchainInfo& swapchainInfo) {
        swapchainInfo.device.waitIdle();

        cleanUp();

        createSwapchain(swapchainInfo);
    }

    /**
     * @brief Cleans up swapchain
     */
    void Swapchain::cleanUp() {
        impl->acquireSemaphores.clear();
        impl->presentSemaphores.clear();
        impl->swapchainImageViews.clear();
        impl->swapchain = nullptr;
    }

    /**
     * @brief Acquires next image index from swapchain
     *
     * @return Image index
     */
    std::optional<uint32_t> Swapchain::acquireNextImage() {
        auto [result, imageIndex] = impl->swapchain.acquireNextImage(
            UINT64_MAX,
            *impl->acquireSemaphores[impl->acquireIndex],
            nullptr
        ); // TODO replace first nullptr with semaphore

        impl->currentImageIndex = imageIndex;

        if (result != vk::Result::eSuccess) {
            return std::nullopt;
        }

        return imageIndex;
    }

    uint32_t Swapchain::getImageCount() {
        return impl->swapchainImages.size();
    }

    TextureFormat Swapchain::getTextureFormat() {
        return Engine::fromVkFormat(impl->swapchainSurfaceFormat.format);
    }

    std::tuple<uint32_t, uint32_t> Swapchain::getExtent() {
        return {impl->swapchainExtent.width, impl->swapchainExtent.height};
    }
} // namespace Engine
