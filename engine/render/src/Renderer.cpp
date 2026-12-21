#include <Renderer.hpp>
#include <array>
#include <command/CommandList.hpp>
#include <descriptor/DescriptorSetLayout.hpp>
#include <device/Device.hpp>
#include <display/Fence.hpp>
#include <display/Swapchain.hpp>
#include <events/EventBus.hpp>
#include <events/impl/platform/WindowResizeEvent.hpp>
#include <format/TextureFormat.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <instance/Instance.hpp>
#include <log/Logger.hpp>
#include <memory/Buffer.hpp>
#include <memory>
#include <pipeline/Pipeline.hpp>
#include <pipeline/PipelineLayout.hpp>
#include <shader/Shader.hpp>
#include <types/GpuStructs.hpp>
#include <types/Vertex.hpp>
#include <utility>
#include <vector>

namespace Engine {
    namespace {
        inline std::vector<Vertex> vertices = {
                {{0, -0.5f}, {1, 0, 0}}, {{0.5f, 0.5f}, {0, 1, 0}}, {{-0.5f, 0.5f}, {0, 0, 1}}};

        inline std::vector<uint32_t> indices = {0, 1, 2};
    } // namespace

    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(Window& window, const Config& config) {
        EventBus::getInstance().addListener(this);

        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();
        swapChain = std::make_unique<Swapchain>();
        frameFence = std::make_unique<Fence>();
        pipelineLayout = std::make_unique<PipelineLayout>();
        pipeline = std::make_unique<Pipeline>();

        if (!instance->createInstance({.window = window,
                                       .applicationName = config.applicationName,
                                       .applicationVersionMajor = config.applicationVersionMajor,
                                       .applicationVersionMinor = config.applicationVersionMinor,
                                       .applicationVersionPatch = config.applicationVersionPatch}))
            return false;

        if (!device->createDevice(*instance))
            return false;

        if (!swapChain->createSwapchain({.device = *device, .instance = *instance, .window = window}))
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

        std::array<DescriptorSetLayout::DescriptorBinding, 1> descriptorBindings{
                {{.binding = 0,
                  .type = DescriptorSetLayout::DescriptorType::UNIFORM_BUFFER,
                  .count = 1,
                  .stage = Shader::ShaderStage::VERTEX}}};

        frameSetLayout = std::make_unique<DescriptorSetLayout>();

        if (!frameSetLayout->createDescriptorSetLayout(*device, {.bindings = descriptorBindings}))
            return false;

        std::array<const DescriptorSetLayout*, 1> layouts{frameSetLayout.get()};

        if (!pipelineLayout->createPipelineLayout(*device, {.setLayouts = layouts}))
            return false;

        std::array<const Shader*, 2> shaders{&vertShader, &fragShader};
        std::array<TextureFormat, 1> colorFormats{swapChain->getTextureFormat()}; // TODO fetch swapchain format
        auto vertexBindings = std::array{Vertex::getVertexBinding()};
        auto vertexAttributes = Vertex::getVertexAttributes();

        if (!pipeline->createGraphicsPipeline({.device = *device,
                                               .layout = *pipelineLayout,
                                               .shaders = shaders,
                                               .vertexBindings = vertexBindings,
                                               .vertexAttributes = vertexAttributes,
                                               .colorFormats = colorFormats,
                                               .depthFormat = TextureFormat::UNDEFINED,
                                               .blendMode = Pipeline::BlendMode::DISABLED,
                                               .cullMode = Pipeline::CullMode::NONE}))
            return false;

        if (!frameFence->createFence({.device = *device, .initialValue = 0}))
            return false;

        commandLists.clear();
        uniformBuffers.clear();
        descriptorSets.clear();
        commandLists.reserve(FRAMES_IN_FLIGHT);
        uniformBuffers.reserve(FRAMES_IN_FLIGHT);
        descriptorSets.reserve(FRAMES_IN_FLIGHT);

        for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
            auto commandList = std::make_unique<CommandList>();

            if (!commandList->createCommandList(*device, {.queueType = CommandList::QueueType::GRAPHICS}))
                return false;

            commandLists.push_back(std::move(commandList));

            auto uniformBuffer = std::make_unique<Buffer>();

            if (!uniformBuffer->createBuffer(*device, {.size = sizeof(FrameUniform),
                                                       .usage = Buffer::BufferUsage::UNIFORM,
                                                       .memoryUsage = Buffer::MemoryUsage::CPU_TO_GPU}))
                return false;

            auto set = std::make_unique<DescriptorSet>();

            if (!set->createDescriptorSet(*device, {.layout = *frameSetLayout}))
                return false;

            set->writeBuffer(0, *uniformBuffer, sizeof(FrameUniform),
                             DescriptorSetLayout::DescriptorType::UNIFORM_BUFFER);

            uniformBuffers.push_back(std::move(uniformBuffer));
            descriptorSets.push_back(std::move(set));
        }

        vertexBuffer = std::make_unique<Buffer>();
        indexBuffer = std::make_unique<Buffer>();

        uint64_t vertexSize = vertices.size() * sizeof(Vertex);
        uint64_t indexSize = indices.size() * sizeof(uint32_t);

        if (!vertexBuffer->createBuffer(*device,
                                        {.size = vertexSize,
                                         .usage = Buffer::BufferUsage::VERTEX | Buffer::BufferUsage::TRANSFER_DST,
                                         .memoryUsage = Buffer::MemoryUsage::GPU_ONLY}))
            return false;

        if (!indexBuffer->createBuffer(*device,
                                       {.size = indexSize,
                                        .usage = Buffer::BufferUsage::INDEX | Buffer::BufferUsage::TRANSFER_DST,
                                        .memoryUsage = Buffer::MemoryUsage::GPU_ONLY}))
            return false;

        auto& upload = *commandLists[0];

        upload.begin();

        Buffer vertexStaging;

        if (!vertexStaging.createBuffer(*device, {.size = vertexSize,
                                                  .usage = Buffer::BufferUsage::TRANSFER_SRC,
                                                  .memoryUsage = Buffer::MemoryUsage::CPU_TO_GPU}))
            return false;

        vertexStaging.write(vertices.data());

        upload.copyBuffer(vertexStaging, *vertexBuffer, vertexSize);

        Buffer indexStaging;

        if (!indexStaging.createBuffer(*device, {.size = indexSize,
                                                 .usage = Buffer::BufferUsage::TRANSFER_SRC,
                                                 .memoryUsage = Buffer::MemoryUsage::CPU_TO_GPU}))
            return false;

        indexStaging.write(indices.data());

        upload.copyBuffer(indexStaging, *indexBuffer, indexSize);

        upload.end();

        device->submitImmediate(upload);
        device->waitIdle();

        return true;
    }

    void Renderer::syncScene(double alpha) {
        // Create render proxies from scene
    }

    void Renderer::renderFrame(Window& window) {
        // wait for inflight fences
        frameFence->wait(frameFenceValues[frameIndex]);

        auto result = swapChain->acquireNextImage(); // add frame finished semaphore

        if (!result.has_value()) {
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = window});
            return;
        }

        uint32_t imageIndex = result.value();

        commandLists[frameIndex]->begin();

        commandLists[frameIndex]->beginRendering(
                {.swapchain = *swapChain, .imageIndex = imageIndex, .clearColor = glm::vec4(0, 0, 0, 1)});

        commandLists[frameIndex]->bindPipeline(*pipeline);

        auto [width, height] = swapChain->getExtent();

        FrameUniform uniform{};

        uniform.modelView = glm::mat4{1} * glm::lookAt(glm::vec3(0, 0, 2), glm::vec3(0), glm::vec3(0, 1, 0));
        uniform.projection = glm::perspective(glm::radians(60.0f) /* TODO add FOV */,
                                              static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);

        uniformBuffers[frameIndex]->write(&uniform);

        commandLists[frameIndex]->bindDescriptorSet(*pipelineLayout, 0, *descriptorSets[frameIndex]);

        commandLists[frameIndex]->setViewport(0, 0, width, height); // TODO remove hard coded viewport

        commandLists[frameIndex]->setScissor(0, 0, width, height);

        commandLists[frameIndex]->bindVertexBuffer(*vertexBuffer, 0);

        commandLists[frameIndex]->bindIndexBuffer(*indexBuffer, CommandList::IndexType::UINT32);

        commandLists[frameIndex]->drawIndexed(indices.size());

        commandLists[frameIndex]->endRendering();

        commandLists[frameIndex]->end();

        frameFenceValues[frameIndex] = ++nextFenceValue;

        device->submit({.commandList = *commandLists[frameIndex],
                        .presentTarget = *swapChain,
                        .fence = *frameFence,
                        .fenceValue = frameFenceValues[frameIndex]});

        device->present(*swapChain);

        if (frameBufferResized) {
            frameBufferResized = false;
            swapChain->recreateSwapchain({.device = *device, .instance = *instance, .window = window});
        }

        // device->waitIdle(); // TODO remove when in flight fences are finished

        frameIndex = (frameIndex + 1) % FRAMES_IN_FLIGHT;
    }

    void Renderer::cleanUp() {
        device->waitIdle();
        swapChain->cleanUp();
    }

    void Renderer::onEvent(const WindowResizeEvent& event) {
        if (event.width == 0 || event.height == 0)
            return;

        frameBufferResized = true;
    }
} // namespace Engine
