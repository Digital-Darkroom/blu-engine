#include <Renderer.hpp>
#include <command/CommandList.hpp>
#include <device/Device.hpp>
#include <display/Fence.hpp>
#include <display/Semaphore.hpp>
#include <display/Swapchain.hpp>
#include <events/EventBus.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>
#include <glm/ext/vector_float4.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <utility>

namespace Engine {
    inline static constexpr const uint32_t FRAMES_IN_FLIGHT = 3;

    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(const Config& config) {
        EventBus::getInstance().addListener(this);

        window = &config.window; // save so render frame can use for recreating the swapchain

        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();
        swapChain = std::make_unique<Swapchain>();

        if (!instance->createInstance({.window = config.window,
                                       .applicationName = config.applicationName,
                                       .applicationVersionMajor = config.applicationVersionMajor,
                                       .applicationVersionMinor = config.applicationVersionMinor,
                                       .applicationVersionPatch = config.applicationVersionPatch}))
            return false;

        if (!device->createDevice({.instance = *instance}))
            return false;

        if (!swapChain->createSwapchain(
                    {.device = *device, .instance = *instance, .window = config.window, .vsync = false}))
            return false;

        commandLists.clear();
        presentCompleteSemaphores.clear();
        inFlightFences.clear();
        commandLists.reserve(FRAMES_IN_FLIGHT);
        presentCompleteSemaphores.reserve(FRAMES_IN_FLIGHT);
        inFlightFences.reserve(FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
            auto commandList = std::make_unique<CommandList>();

            if (!commandList->createCommandList({.device = *device, .queueType = CommandList::QueueType::GRAPHICS}))
                return false;

            commandLists.push_back(std::move(commandList));

            auto presentCompleteSemaphore = std::make_unique<Semaphore>();

            if (!presentCompleteSemaphore->createSemaphore({.device = *device}))
                return false;

            presentCompleteSemaphores.push_back(std::move(presentCompleteSemaphore));

            auto inFlightFence = std::make_unique<Fence>();

            if (!inFlightFence->createFence({.device = *device, .signaled = true}))
                return false;

            inFlightFences.push_back(std::move(inFlightFence));
        }

        const uint32_t imageCount = swapChain->getImageCount();

        renderFinishedSemaphores.clear();

        renderFinishedSemaphores.reserve(FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < imageCount; i++) {
            auto renderFinishedSemaphore = std::make_unique<Semaphore>();

            if (!renderFinishedSemaphore->createSemaphore({.device = *device}))
                return false;

            renderFinishedSemaphores.push_back(std::move(renderFinishedSemaphore));
        }

        return true;
    }

    void Renderer::syncScene() {}

    void Renderer::renderFrame() {
        // wait for inflight fences
        inFlightFences[frameIndex]->wait();

        auto [result, imageIndex] = swapChain->acquireNextImage(
                {.imageAvailableSemaphore = *presentCompleteSemaphores[frameIndex]}); // add frame finished semaphore

        if (result == Swapchain::AcquireResult::OUT_OF_DATE) {
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = *window, .vsync = false});
            return;
        }

        if (result != Swapchain::AcquireResult::SUCESS && result != Swapchain::AcquireResult::SUBOPTIMAL) {
            Logger::error("Failed to acquire swapchain image");
            return;
        }

        commandLists[frameIndex]->begin();

        commandLists[frameIndex]->beginRendering(
                {.swapchain = *swapChain, .imageIndex = imageIndex, .clearColor = glm::vec4(0, 1, 0, 1)});

        commandLists[frameIndex]->endRendering();

        commandLists[frameIndex]->end();

        device->submit({.commandList = *commandLists[frameIndex],
                        .waitSemaphore = *presentCompleteSemaphores[frameIndex],
                        .signalSemaphore = *renderFinishedSemaphores[imageIndex],
                        .fence = *inFlightFences[frameIndex]});

        device->present({.swapchain = *swapChain,
                         .waitSemaphore = *renderFinishedSemaphores[imageIndex],
                         .imageIndex = imageIndex});

        if ((result == Swapchain::AcquireResult::SUBOPTIMAL) || (result == Swapchain::AcquireResult::OUT_OF_DATE) ||
            frameBufferResized) {
            frameBufferResized = false;
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = *window, .vsync = false});
        }

        // device->waitIdle(); // TODO remove when in flight fences are finished

        frameIndex = (frameIndex + 1) % FRAMES_IN_FLIGHT;
    }

    void Renderer::cleanUp() {
        device->waitIdle();
        swapChain->cleanUp();
    }

    void Renderer::onEvent(const WindowResizeEvent& event) {
        while (event.width == 0 || event.height == 0) {
        }

        frameBufferResized = true;
    }
} // namespace Engine
