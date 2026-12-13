#include <Renderer.hpp>
#include <command/CommandList.hpp>
#include <device/Device.hpp>
#include <display/Fence.hpp>
#include <display/Swapchain.hpp>
#include <events/EventBus.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>
#include <format/TextureFormat.hpp>
#include <glm/ext/vector_float4.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <pipeline/Pipeline.hpp>
#include <pipeline/PipelineLayout.hpp>
#include <shader/Shader.hpp>
#include <utility>

namespace Engine {
    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(const Config& config) {
        EventBus::getInstance().addListener(this);

        window = &config.window; // save so render frame can use for recreating the swapchain

        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();
        swapChain = std::make_unique<Swapchain>();
        frameFence = std::make_unique<Fence>();
        pipelineLayout = std::make_unique<PipelineLayout>();
        pipeline = std::make_unique<Pipeline>();

        if (!instance->createInstance({.window = config.window,
                                       .applicationName = config.applicationName,
                                       .applicationVersionMajor = config.applicationVersionMajor,
                                       .applicationVersionMinor = config.applicationVersionMinor,
                                       .applicationVersionPatch = config.applicationVersionPatch}))
            return false;

        if (!device->createDevice({.instance = *instance}))
            return false;

        if (!swapChain->createSwapchain({.device = *device, .instance = *instance, .window = config.window}))
            return false;

        Shader vertShader;

        if (!vertShader.createShader({.device = *device,
                                      .stage = Shader::ShaderStage::VERTEX,
                                      .shaderFilePath = "resources/shaders/MainShader.slang",
                                      .moduleName = "main",
                                      .entryPoint = "vertMain"}))
            return false;

        Shader fragShader;

        if (!fragShader.createShader({.device = *device,
                                      .stage = Shader::ShaderStage::FRAGMENT,
                                      .shaderFilePath = "resources/shaders/MainShader.slang",
                                      .moduleName = "main",
                                      .entryPoint = "fragMain"}))
            return false;

        if (!pipelineLayout->createPipelineLayout({.device = *device}))
            return false;

        std::array<const Shader*, 2> shaders{&vertShader, &fragShader};
        std::array<TextureFormat, 1> colorFormats{swapChain->getTextureFormat()}; // TODO fetch swapchain format

        if (!pipeline->createGraphicsPipeline({.device = *device,
                                               .layout = *pipelineLayout,
                                               .shaders = shaders,
                                               .vertexBindings = {},
                                               .vertexAttributes = {},
                                               .colorFormats = colorFormats,
                                               .depthFormat = TextureFormat::UNDEFINED,
                                               .blendMode = Pipeline::BlendMode::DISABLED,
                                               .cullMode = Pipeline::CullMode::NONE}))
            return false;

        if (!frameFence->createFence({.device = *device, .initialValue = 0}))
            return false;

        commandLists.clear();
        commandLists.reserve(FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
            auto commandList = std::make_unique<CommandList>();

            if (!commandList->createCommandList({.device = *device, .queueType = CommandList::QueueType::GRAPHICS}))
                return false;

            commandLists.push_back(std::move(commandList));
        }

        return true;
    }

    void Renderer::syncScene() {}

    void Renderer::renderFrame() {
        // wait for inflight fences
        frameFence->wait(frameFenceValues[frameIndex]);

        auto result = swapChain->acquireNextImage(); // add frame finished semaphore

        if (!result.has_value()) {
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = *window});
            return;
        }

        uint32_t imageIndex = result.value();

        commandLists[frameIndex]->begin();

        commandLists[frameIndex]->beginRendering(
                {.swapchain = *swapChain, .imageIndex = imageIndex, .clearColor = glm::vec4(0, 0, 0, 1)});

        commandLists[frameIndex]->bindPipeline(*pipeline);

        auto [width, height] = swapChain->getExtent();

        commandLists[frameIndex]->setViewport(0, 0, width, height); // TODO remove hard coded viewport

        commandLists[frameIndex]->setScissor(0, 0, width, height);

        commandLists[frameIndex]->draw(3);

        commandLists[frameIndex]->endRendering();

        commandLists[frameIndex]->end();

        frameFenceValues[frameIndex] = ++nextFenceValue;

        device->submit({.commandList = *commandLists[frameIndex],
                        .presentTarget = *swapChain,
                        .fence = *frameFence,
                        .fenceValue = frameFenceValues[frameIndex]});

        device->present({
                .swapchain = *swapChain,
        });

        if (frameBufferResized) {
            frameBufferResized = false;
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = *window});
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
