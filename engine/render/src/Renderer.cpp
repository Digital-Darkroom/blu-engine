#include <Renderer.hpp>
#include <device/Device.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    bool Renderer::init(const Config& config) {
        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();

        instance->createInstance({.window = config.window,
                                  .applicationName = config.applicationName,
                                  .applicationVersionMajor = config.applicationVersionMajor,
                                  .applicationVersionMinor = config.applicationVersionMinor,
                                  .applicationVersionPatch = config.applicationVersionPatch});
        device->createDevice(*instance);

        return true;
    }

    void Renderer::syncScene() {}

    void Renderer::renderFrame() {}
} // namespace Engine
