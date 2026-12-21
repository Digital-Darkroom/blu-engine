#include "vulkan/pipeline/VulkanPipelineLayout.hpp"
#include <memory>
#include <pipeline/PipelineLayout.hpp>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/descriptor/VulkanDescriptorSetLayout.hpp"
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    PipelineLayout::PipelineLayout() = default;

    PipelineLayout::~PipelineLayout() = default;

    /**
     * @brief Creates pipeline layout
     *
     * @param info Pipeline create info
     * @return False on failure
     */
    bool PipelineLayout::createPipelineLayout(Device& device, const PipelineLayoutInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        std::vector<vk::DescriptorSetLayout> layouts;

        layouts.reserve(info.setLayouts.size());

        for (auto& layout: info.setLayouts) {
            layouts.push_back(layout->getImpl()->descriptorSetLayout);
        }

        vk::PipelineLayoutCreateInfo createInfo{.setLayoutCount = static_cast<uint32_t>(layouts.size()),
                                                .pSetLayouts = layouts.data()};

        newImpl->layout = vk::raii::PipelineLayout(device.getImpl()->device, createInfo);

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
