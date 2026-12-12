#include "vulkan/pipeline/VulkanPipelineLayout.hpp"
#include <memory>
#include <pipeline/PipelineLayout.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"

namespace Engine {
    PipelineLayout::PipelineLayout() = default;

    PipelineLayout::~PipelineLayout() = default;

    /**
     * @brief Creates pipeline layout
     *
     * @param info Pipeline create info
     * @return False on failure
     */
    bool PipelineLayout::createPipelineLayout(const PipelineLayoutInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        const vk::PipelineLayoutCreateInfo createInfo{

        };

        newImpl->layout = vk::raii::PipelineLayout(info.device.getImpl()->device, createInfo);

        impl = std::move(newImpl);

        return false;
    }
} // namespace Engine
