#include "vulkan/pipeline/VulkanPipeline.hpp"
#include <console/CVarRegistry.hpp>
#include <cstdint>
#include <device/Device.hpp>
#include <format/TextureFormat.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <pipeline/Pipeline.hpp>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/format/VulkanTextureFormat.hpp"
#include "vulkan/pipeline/VulkanPipelineLayout.hpp"
#include "vulkan/shader/VulkanShader.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    Pipeline::Pipeline() = default;

    Pipeline::~Pipeline() = default;

    bool Pipeline::createGraphicsPipeline(const GraphicsPipelineInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        std::vector<vk::PipelineShaderStageCreateInfo> stages;

        stages.reserve(info.shaders.size());

        for (const auto* shader: info.shaders) {
            stages.push_back({.stage =
                                      [&shader]() {
                                          switch (shader->getImpl()->stage) {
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
                                              case Shader::ShaderStage::MISS:
                                              case Shader::ShaderStage::CLOSEST_HIT:
                                              case Shader::ShaderStage::ANY_HIT:
                                              case Shader::ShaderStage::INTERSECTION:
                                              case Shader::ShaderStage::CALLABLE:
                                                  Logger::error("Graphics pipeline doesn't support raytracing");
                                                  return vk::ShaderStageFlagBits::eVertex;
                                              case Shader::ShaderStage::COMPUTE:
                                                  Logger::error("Graphics pipeline doesn't support compute");
                                                  return vk::ShaderStageFlagBits::eVertex;
                                          }
                                      }(),
                              .module = *shader->getImpl()->module,
                              .pName = shader->getImpl()->entryPoint.c_str()});
        }

        std::vector<vk::VertexInputBindingDescription> bindings;

        bindings.reserve(info.vertexBindings.size());

        for (const auto& binding: info.vertexBindings) {
            bindings.push_back(
                    {.binding = binding.binding, .stride = binding.stride, .inputRate = vk::VertexInputRate::eVertex});
        }

        std::vector<vk::VertexInputAttributeDescription> attributes;

        attributes.reserve(info.vertexAttributes.size());

        for (const auto& attribute: info.vertexAttributes) {
            attributes.push_back({.location = attribute.location,
                                  .binding = attribute.binding,
                                  .format =
                                          [&attribute]() {
                                              switch (attribute.format) {
                                                  case VertexFormat::FLOAT:
                                                      return vk::Format::eR32Sfloat;
                                                  case VertexFormat::FLOAT2:
                                                      return vk::Format::eR32G32Sfloat;
                                                  case VertexFormat::FLOAT3:
                                                      return vk::Format::eR32G32B32Sfloat;
                                                  case VertexFormat::FLOAT4:
                                                      return vk::Format::eR32G32B32A32Sfloat;
                                                  case VertexFormat::UINT4:
                                                      return vk::Format::eR32G32B32A32Uint;
                                                      break;
                                              }
                                          }(),
                                  .offset = attribute.offset});
        }

        vk::PipelineVertexInputStateCreateInfo vertexInput{
                .vertexBindingDescriptionCount = static_cast<uint32_t>(bindings.size()),
                .pVertexBindingDescriptions = bindings.data(),
                .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributes.size()),
                .pVertexAttributeDescriptions = attributes.data(),
        };

        vk::PipelineInputAssemblyStateCreateInfo inputAssembly{.topology = vk::PrimitiveTopology::eTriangleList};

        vk::PipelineViewportStateCreateInfo viewport{.viewportCount = 1, .scissorCount = 1};


        vk::PipelineRasterizationStateCreateInfo rasterization{
                .polygonMode = CVarRegistry::getInstance().getCVarByName<bool>("wireframes")->getValue()
                                       ? vk::PolygonMode::eLine
                                       : vk::PolygonMode::eFill, // NOTE: use eLine for wires
                .cullMode =
                        [&info]() {
                            switch (info.cullMode) {
                                case CullMode::NONE:
                                    return vk::CullModeFlagBits::eNone;
                                case CullMode::FRONT:
                                    return vk::CullModeFlagBits::eFront;
                                case CullMode::BACK:
                                    return vk::CullModeFlagBits::eBack;
                            }
                        }(),
                .frontFace = vk::FrontFace::eCounterClockwise,
                .lineWidth = 1};

        vk::PipelineMultisampleStateCreateInfo multisample{.rasterizationSamples = vk::SampleCountFlagBits::e1};

        bool hasDepth = info.depthFormat != TextureFormat::UNDEFINED;

        vk::PipelineDepthStencilStateCreateInfo depthStencil{.depthTestEnable = hasDepth && info.depthTest,
                                                             .depthWriteEnable = hasDepth && info.depthWrite,
                                                             .depthCompareOp = vk::CompareOp::eLessOrEqual};

        std::vector<vk::PipelineColorBlendAttachmentState> blendAttachments;

        blendAttachments.assign(info.colorFormats.size(), [&info]() {
            constexpr auto writeAll = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
                                      vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA;

            switch (info.blendMode) {
                case BlendMode::BLEND:
                    return vk::PipelineColorBlendAttachmentState{
                            .blendEnable = true,
                            .srcColorBlendFactor = vk::BlendFactor::eSrcAlpha,
                            .dstColorBlendFactor = vk::BlendFactor::eOneMinusSrcAlpha,
                            .colorBlendOp = vk::BlendOp::eAdd,
                            .srcAlphaBlendFactor = vk::BlendFactor::eOne,
                            .dstAlphaBlendFactor = vk::BlendFactor::eZero,
                            .alphaBlendOp = vk::BlendOp::eAdd,
                            .colorWriteMask = writeAll,
                    };
                case BlendMode::ADD:
                    return vk::PipelineColorBlendAttachmentState{
                            .blendEnable = true,
                            .srcColorBlendFactor = vk::BlendFactor::eOne,
                            .dstColorBlendFactor = vk::BlendFactor::eOne,
                            .colorBlendOp = vk::BlendOp::eAdd,
                            .srcAlphaBlendFactor = vk::BlendFactor::eOne,
                            .dstAlphaBlendFactor = vk::BlendFactor::eOne,
                            .alphaBlendOp = vk::BlendOp::eAdd,
                            .colorWriteMask = writeAll,
                    };
                case BlendMode::DISABLED:
                default:
                    return vk::PipelineColorBlendAttachmentState{.blendEnable = false, .colorWriteMask = writeAll};
            }
        }());

        vk::PipelineColorBlendStateCreateInfo colorBlend{.logicOp = vk::LogicOp::eCopy,
                                                         .attachmentCount =
                                                                 static_cast<uint32_t>(blendAttachments.size()),
                                                         .pAttachments = blendAttachments.data()};

        std::array dynamicStates{
                vk::DynamicState::eViewport,
                vk::DynamicState::eScissor,
                /*vk::DynamicState::ePrimitiveTopology, vk::DynamicState::eLineWidth,
                vk::DynamicState::eBlendConstants*/
        };

        vk::PipelineDynamicStateCreateInfo dynamicState{.dynamicStateCount =
                                                                static_cast<uint32_t>(dynamicStates.size()),
                                                        .pDynamicStates = dynamicStates.data()};

        std::vector<vk::Format> colorFormats;

        colorFormats.reserve(info.colorFormats.size());

        for (auto format: info.colorFormats) {
            colorFormats.push_back(toVkFormat(format));
        }

        vk::PipelineRenderingCreateInfo rendering{.colorAttachmentCount = static_cast<uint32_t>(colorFormats.size()),
                                                  .pColorAttachmentFormats = colorFormats.data(),
                                                  .depthAttachmentFormat = hasDepth ? toVkFormat(info.depthFormat)
                                                                                    : vk::Format::eUndefined};

        vk::GraphicsPipelineCreateInfo createInfo{
                .stageCount = static_cast<uint32_t>(stages.size()),
                .pStages = stages.data(),
                .pVertexInputState = &vertexInput,
                .pInputAssemblyState = &inputAssembly,
                .pViewportState = &viewport,
                .pRasterizationState = &rasterization,
                .pMultisampleState = &multisample,
                .pDepthStencilState = hasDepth ? &depthStencil : nullptr,
                .pColorBlendState = &colorBlend,
                .pDynamicState = &dynamicState,
                .layout = *info.layout.getImpl()->layout,
                .renderPass = nullptr,
                .subpass = 0,
        };

        createInfo.setPNext(&rendering);

        newImpl->pipeline = vk::raii::Pipeline(info.device.getImpl()->device, nullptr, createInfo);

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
