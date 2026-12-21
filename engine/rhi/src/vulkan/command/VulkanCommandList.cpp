#include "vulkan/command/VulkanCommandList.hpp"
#include <command/CommandList.hpp>
#include <cstdint>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <log/Logger.hpp>
#include <memory/Buffer.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/VulkanUtils.hpp"
#include "vulkan/descriptor/VulkanDescriptorSet.hpp"
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/display/VulkanSwapchain.hpp"
#include "vulkan/memory/VulkanBuffer.hpp"
#include "vulkan/pipeline/VulkanPipeline.hpp"
#include "vulkan/pipeline/VulkanPipelineLayout.hpp"
#include "vulkan/vulkan.hpp"

namespace Engine {
    namespace {
        void transitionImageLayout(vk::CommandBuffer commandBuffer, vk::Image image, vk::ImageLayout oldLayout,
                                   vk::ImageLayout newLayout, vk::AccessFlags srcAccess, vk::AccessFlags dstAccess,
                                   vk::PipelineStageFlags srcStage, vk::PipelineStageFlags dstStage) {
            vk::ImageMemoryBarrier barrier{.srcAccessMask = srcAccess,
                                           .dstAccessMask = dstAccess,
                                           .oldLayout = oldLayout,
                                           .newLayout = newLayout,
                                           .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                                           .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                                           .image = image,
                                           .subresourceRange = {
                                                   .aspectMask = vk::ImageAspectFlagBits::eColor,
                                                   .baseMipLevel = 0,
                                                   .levelCount = 1,
                                                   .baseArrayLayer = 0,
                                                   .layerCount = 1,
                                           }};

            commandBuffer.pipelineBarrier(srcStage, dstStage, {}, {}, {}, barrier);
        }
    } // namespace

    CommandList::CommandList() = default;

    CommandList::~CommandList() = default;

    /**
     * @brief Creates Vulkan command pool and buffer
     *
     * @param commandListInfo Command buffer and pool create info
     * @return False on failure
     */
    bool CommandList::createCommandList(Device& device, const CommandListInfo& commandListInfo) {
        const Device::Impl* deviceImpl = device.getImpl();

        auto newImpl = std::make_unique<Impl>();

        vk::CommandPoolCreateInfo poolCreateInfo{.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
                                                 .queueFamilyIndex = deviceImpl->queueIndex};

        VK_TRY(newImpl->commandPool = vk::raii::CommandPool(deviceImpl->device, poolCreateInfo));

        vk::CommandBufferAllocateInfo allocInfo{
                .commandPool = *newImpl->commandPool,
                .level = vk::CommandBufferLevel::ePrimary,
                .commandBufferCount = 1,
        };

        auto buffers = deviceImpl->device.allocateCommandBuffers(allocInfo);
        newImpl->commandBuffer = std::move(buffers.front());

        impl = std::move(newImpl);

        return true;
    }

    /**
     * @brief Resets buffer and begins
     */
    void CommandList::begin() {
        impl->commandBuffer.reset();
        impl->commandBuffer.begin({.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit});
    }

    /**
     * @brief Ends command buffer
     */
    void CommandList::end() { impl->commandBuffer.end(); }

    /**
     * @brief Starts rendering
     *
     * @param renderingInfo Rendering info
     */
    void CommandList::beginRendering(const RenderingInfo& renderingInfo) {
        const Swapchain::Impl* swapchainImpl = renderingInfo.swapchain.getImpl();

        impl->currentSwapChain = &renderingInfo.swapchain;
        impl->currentImageIndex = renderingInfo.imageIndex;

        const vk::Image image = swapchainImpl->swapchainImages[renderingInfo.imageIndex];
        const vk::ImageView imageView = *swapchainImpl->swapchainImageViews[renderingInfo.imageIndex];

        transitionImageLayout(impl->commandBuffer, image, vk::ImageLayout::eUndefined,
                              vk::ImageLayout::eColorAttachmentOptimal, {}, vk::AccessFlagBits::eColorAttachmentWrite,
                              vk::PipelineStageFlagBits::eColorAttachmentOutput,
                              vk::PipelineStageFlagBits::eColorAttachmentOutput);

        vk::ClearValue clearValue{};

        clearValue.color.float32[0] = renderingInfo.clearColor.r;
        clearValue.color.float32[1] = renderingInfo.clearColor.g;
        clearValue.color.float32[2] = renderingInfo.clearColor.b;
        clearValue.color.float32[3] = renderingInfo.clearColor.a;

        vk::RenderingAttachmentInfo colorAttachment{.imageView = imageView,
                                                    .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
                                                    .loadOp = vk::AttachmentLoadOp::eClear,
                                                    .storeOp = vk::AttachmentStoreOp::eStore,
                                                    .clearValue = clearValue};

        vk::RenderingInfo renderingInfo1{.renderArea = {.offset = {0, 0}, .extent = swapchainImpl->swapchainExtent},
                                         .layerCount = 1,
                                         .colorAttachmentCount = 1,
                                         .pColorAttachments = &colorAttachment};

        impl->commandBuffer.beginRendering(renderingInfo1);
    }

    void CommandList::endRendering() {
        impl->commandBuffer.endRendering();

        const vk::Image image = impl->currentSwapChain->getImpl()->swapchainImages[impl->currentImageIndex];

        transitionImageLayout(impl->commandBuffer, image, vk::ImageLayout::eColorAttachmentOptimal,
                              vk::ImageLayout::ePresentSrcKHR, vk::AccessFlagBits::eColorAttachmentWrite, {},
                              vk::PipelineStageFlagBits::eColorAttachmentOutput,
                              vk::PipelineStageFlagBits::eBottomOfPipe);

        impl->currentSwapChain = nullptr;
    }

    void CommandList::bindPipeline(const Pipeline& pipeline) { // TODO add compute and raytracing pipelines
        impl->commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *pipeline.getImpl()->pipeline);
    }

    void CommandList::bindDescriptorSet(const PipelineLayout& layout, uint32_t setIndex, const DescriptorSet& set) {
        impl->commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, layout.getImpl()->layout, setIndex,
                                               *set.getImpl()->descriptorSet, nullptr);
    }

    void CommandList::setViewport(float x, float y, float width, float height, float minDepth, float maxDepth) {
        vk::Viewport viewport{
                .x = x, .y = y, .width = width, .height = height, .minDepth = minDepth, .maxDepth = maxDepth};

        impl->commandBuffer.setViewport(0, viewport);
    }

    void CommandList::setScissor(int x, int y, uint32_t width, uint32_t height) {
        vk::Rect2D scissor{.offset = {x, y}, .extent = {width, height}};

        impl->commandBuffer.setScissor(0, scissor);
    }

    void CommandList::copyBuffer(const Buffer& src, const Buffer& dst, uint64_t size) {
        vk::BufferCopy region{.srcOffset = 0, .dstOffset = 0, .size = size};

        impl->commandBuffer.copyBuffer(src.getImpl()->buffer, dst.getImpl()->buffer, region);
    }

    void CommandList::bindVertexBuffer(const Buffer& buffer, uint32_t binding) {
        vk::Buffer vkBuffer = buffer.getImpl()->buffer;

        impl->commandBuffer.bindVertexBuffers(binding, vkBuffer, {0});
    }

    void CommandList::bindIndexBuffer(const Buffer& buffer, IndexType type) {
        impl->commandBuffer.bindIndexBuffer(buffer.getImpl()->buffer, 0, [type]() {
            switch (type) {
                case IndexType::UINT16:
                    return vk::IndexType::eUint16;
                case IndexType::UINT32:
                    return vk::IndexType::eUint32;
            }
        }());
    }

    void CommandList::draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstace) {
        impl->commandBuffer.draw(vertexCount, instanceCount, firstVertex, firstInstace);
    }

    void CommandList::drawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex,
                                  uint32_t firstInstance) {
        impl->commandBuffer.drawIndexed(indexCount, instanceCount, firstIndex, 0, firstInstance);
    }
} // namespace Engine
