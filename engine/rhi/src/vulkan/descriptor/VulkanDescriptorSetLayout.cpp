#include "vulkan/descriptor/VulkanDescriptorSetLayout.hpp"
#include <descriptor/DescriptorSetLayout.hpp>
#include <device/Device.hpp>
#include <memory>
#include <vector>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    DescriptorSetLayout::DescriptorSetLayout() = default;

    DescriptorSetLayout::~DescriptorSetLayout() = default;

    /**
     * @brief Creates descriptor set layout
     *
     * @param device Logical device
     * @param info Descriptor set layout create info
     * @return False on failure
     */
    bool DescriptorSetLayout::createDescriptorSetLayout(Device& device, const DescriptorSetLayoutInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        std::vector<vk::DescriptorSetLayoutBinding> bindings;

        bindings.reserve(info.bindings.size());

        for (auto& binding: info.bindings) {
            vk::DescriptorSetLayoutBinding vkBinding{
                    .binding = binding.binding,
                    .descriptorType =
                            [&binding]() {
                                switch (binding.type) {
                                    case DescriptorType::UNIFORM_BUFFER:
                                        return vk::DescriptorType::eUniformBuffer;
                                    case DescriptorType::STORAGE_BUFFER:
                                        return vk::DescriptorType::eStorageBuffer;
                                    case DescriptorType::SAMPLED_IMAGE:
                                        return vk::DescriptorType::eSampledImage;
                                    case DescriptorType::SAMPLER:
                                        return vk::DescriptorType::eSampler;
                                }
                            }(),
                    .descriptorCount = binding.count,
                    .stageFlags =
                            [&binding]() {
                                switch (binding.stage) {
                                    case Shader::ShaderStage::VERTEX:
                                        return vk::ShaderStageFlagBits::eVertex;
                                    case Shader::ShaderStage::FRAGMENT:
                                        return vk::ShaderStageFlagBits::eFragment;
                                    case Shader::ShaderStage::GEOMETRY:
                                        return vk::ShaderStageFlagBits::eGeometry;
                                    case Shader::ShaderStage::TESSELATION_CONTROL:
                                        return vk::ShaderStageFlagBits::eTessellationControl;
                                    case Shader::ShaderStage::TESSELATION_EVAL:
                                        return vk::ShaderStageFlagBits::eTessellationEvaluation;
                                    case Shader::ShaderStage::TASK:
                                        return vk::ShaderStageFlagBits::eTaskEXT;
                                    case Shader::ShaderStage::MESH:
                                        return vk::ShaderStageFlagBits::eMeshEXT;
                                    case Shader::ShaderStage::RAYGEN:
                                        return vk::ShaderStageFlagBits::eRaygenKHR;
                                    case Shader::ShaderStage::MISS:
                                        return vk::ShaderStageFlagBits::eMissKHR;
                                    case Shader::ShaderStage::CLOSEST_HIT:
                                        return vk::ShaderStageFlagBits::eClosestHitKHR;
                                    case Shader::ShaderStage::ANY_HIT:
                                        return vk::ShaderStageFlagBits::eAnyHitKHR;
                                    case Shader::ShaderStage::INTERSECTION:
                                        return vk::ShaderStageFlagBits::eIntersectionKHR;
                                    case Shader::ShaderStage::CALLABLE:
                                        return vk::ShaderStageFlagBits::eCallableKHR;
                                    case Shader::ShaderStage::COMPUTE:
                                        return vk::ShaderStageFlagBits::eCompute;
                                }
                            }(),
            };

            bindings.push_back(vkBinding);
        }

        vk::DescriptorSetLayoutCreateInfo createInfo{.bindingCount = static_cast<uint32_t>(bindings.size()),
                                                     .pBindings = bindings.data()};

        newImpl->descriptorSetLayout = vk::raii::DescriptorSetLayout(device.getImpl()->device, createInfo);

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
