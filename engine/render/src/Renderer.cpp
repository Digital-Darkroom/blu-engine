#include <Renderer.hpp>
#include <command/CommandList.hpp>
#include <device/Device.hpp>
#include <display/Semaphore.hpp>
#include <display/Swapchain.hpp>
#include <glm/ext/vector_float4.hpp>
#include <instance/Instance.hpp>
#include <memory>
#include <utility>

namespace Engine {
    inline static constexpr const uint32_t FRAMES_IN_FLIGHT = 3;

    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(const Config& config) {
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
        renderFinishedSemaphores.clear();
        commandLists.reserve(FRAMES_IN_FLIGHT);
        presentCompleteSemaphores.reserve(FRAMES_IN_FLIGHT);
        renderFinishedSemaphores.reserve(FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
            auto commandList = std::make_unique<CommandList>();

            if (!commandList->createCommandList({.device = *device, .queueType = CommandList::QueueType::GRAPHICS}))
                return false;

            commandLists.push_back(std::move(commandList));

            auto presentCompleteSemaphore = std::make_unique<Semaphore>();

            if (!presentCompleteSemaphore->createSemaphore({.device = *device}))
                return false;

            presentCompleteSemaphores.push_back(std::move(presentCompleteSemaphore));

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

        // reset in flight fences

        uint32_t imageIndex = swapChain->acquireNextImage(
                {.imageAvailableSemaphore = *presentCompleteSemaphores[frameIndex]}); // add frame finished semaphore

        commandLists[frameIndex]->begin();

        commandLists[frameIndex]->beginRendering(
                {.swapchain = *swapChain, .imageIndex = imageIndex, .clearColor = glm::vec4(0, 1, 0, 1)});

        commandLists[frameIndex]->endRendering();

        commandLists[frameIndex]->end();

        device->submit({.commandList = *commandLists[frameIndex],
                        .waitSemaphore = *presentCompleteSemaphores[frameIndex],
                        .signalSemaphore = *renderFinishedSemaphores[frameIndex]});

        device->present({.swapchain = *swapChain,
                         .waitSemaphore = *renderFinishedSemaphores[frameIndex],
                         .imageIndex = imageIndex});

        device->waitIdle(); // TODO remove when in flight fences are finished

        frameIndex = (frameIndex + 1) % FRAMES_IN_FLIGHT;
    }

    void Renderer::cleanUp() {}
} // namespace Engine
