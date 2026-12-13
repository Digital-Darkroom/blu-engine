#include "vulkan/command/VulkanCommandList.hpp"
#include <command/CommandList.hpp>
#include <display/Swapchain.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/VulkanUtils.hpp"
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/display/VulkanSwapchain.hpp"
#include "vulkan/pipeline/VulkanPipeline.hpp"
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
    bool CommandList::createCommandList(const CommandListInfo& commandListInfo) {
        const Device::Impl* deviceImpl = commandListInfo.device.getImpl();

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

    void CommandList::setViewport(float x, float y, float width, float height, float minDepth, float maxDepth) {
        vk::Viewport viewport{
                .x = x, .y = y, .width = width, .height = height, .minDepth = minDepth, .maxDepth = maxDepth};

        impl->commandBuffer.setViewport(0, viewport);
    }

    void CommandList::setScissor(int x, int y, uint32_t width, uint32_t height) {
        vk::Rect2D scissor{.offset = {x, y}, .extent = {width, height}};

        impl->commandBuffer.setScissor(0, scissor);
    }

    void CommandList::draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstace) {
        impl->commandBuffer.draw(vertexCount, instanceCount, firstVertex, firstInstace);
    }
} // namespace Engine
