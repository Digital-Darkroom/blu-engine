#include "vulkan/descriptor/VulkanDescriptorSet.hpp"
#include <cstdint>
#include <descriptor/DescriptorSet.hpp>
#include <descriptor/DescriptorSetLayout.hpp>
#include <device/Device.hpp>
#include <memory>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/descriptor/VulkanDescriptorSetLayout.hpp"
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/memory/VulkanBuffer.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    DescriptorSet::DescriptorSet() = default;

    DescriptorSet::~DescriptorSet() = default;

    bool DescriptorSet::createDescriptorSet(Device& device, const DescriptorSetInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        newImpl->device = &device;

        vk::DescriptorSetLayout layout = info.layout.getImpl()->descriptorSetLayout;

        vk::DescriptorSetAllocateInfo allocInfo{
                .descriptorPool = device.getImpl()->descriptorPool, .descriptorSetCount = 1, .pSetLayouts = &layout};

        auto sets = vk::raii::DescriptorSets(newImpl->device->getImpl()->device, allocInfo);

        newImpl->descriptorSet = std::move(sets.front());

        impl = std::move(newImpl);

        return true;
    }

    void DescriptorSet::writeBuffer(uint32_t binding, const Buffer& buffer, uint64_t size,
                                    DescriptorSetLayout::DescriptorType type) {
        vk::DescriptorBufferInfo bufferInfo{.buffer = buffer.getImpl()->buffer, .offset = 0, .range = size};

        vk::WriteDescriptorSet write{.dstSet = impl->descriptorSet,
                                     .dstBinding = binding,
                                     .dstArrayElement = 0,
                                     .descriptorCount = 1,
                                     .descriptorType =
                                             [type]() {
                                                 switch (type) {
                                                     case DescriptorSetLayout::DescriptorType::UNIFORM_BUFFER:
                                                         return vk::DescriptorType::eUniformBuffer;
                                                     case DescriptorSetLayout::DescriptorType::STORAGE_BUFFER:
                                                         return vk::DescriptorType::eStorageBuffer;
                                                     case DescriptorSetLayout::DescriptorType::SAMPLED_IMAGE:
                                                         return vk::DescriptorType::eSampledImage;
                                                     case DescriptorSetLayout::DescriptorType::SAMPLER:
                                                         return vk::DescriptorType::eSampler;
                                                 }
                                             }(),
                                     .pBufferInfo = &bufferInfo};

        impl->device->getImpl()->device.updateDescriptorSets(write, nullptr);
    }
} // namespace Engine
