#include <Renderer.hpp>
#include <device/Device.hpp>
#include <display/Swapchain.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(const Config& config) {
        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();
        swapChain = std::make_unique<Swapchain>();

        instance->createInstance({.window = config.window,
                                  .applicationName = config.applicationName,
                                  .applicationVersionMajor = config.applicationVersionMajor,
                                  .applicationVersionMinor = config.applicationVersionMinor,
                                  .applicationVersionPatch = config.applicationVersionPatch});
        device->createDevice({.instance = *instance});
        swapChain->createSwapchain({.device = *device, .instance = *instance, .window = config.window, .vsync = false});

        return true;
    }

    void Renderer::syncScene() {}

    void Renderer::renderFrame() {}
} // namespace Engine
