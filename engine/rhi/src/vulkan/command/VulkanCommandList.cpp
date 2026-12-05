#include "vulkan/command/VulkanCommandList.hpp"
#include <command/CommandList.hpp>
#include <display/Swapchain.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"
#include "vulkan/display/VulkanSwapchain.hpp"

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
        try {
            const Device::Impl* deviceImpl = commandListInfo.device.getImpl();

            auto newImpl = std::make_unique<Impl>();

            vk::CommandPoolCreateInfo poolCreateInfo{.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
                                                     .queueFamilyIndex = deviceImpl->queueIndex};

            newImpl->commandPool = vk::raii::CommandPool(deviceImpl->device, poolCreateInfo);

            vk::CommandBufferAllocateInfo allocInfo{
                    .commandPool = *newImpl->commandPool,
                    .level = vk::CommandBufferLevel::ePrimary,
                    .commandBufferCount = 1,
            };

            auto buffers = deviceImpl->device.allocateCommandBuffers(allocInfo);
            newImpl->commandBuffer = std::move(buffers.front());

            impl = std::move(newImpl);

            return true;
        } catch (const vk::SystemError& error) {
            Logger::error("{}", error.what());
            return false;
        }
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
} // namespace Engine
