#include <Renderer.hpp>
#include <device/Device.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    void Renderer::init(const Config& config) {
        instance = std::make_unique<Instance>();
        device = std::make_unique<Device>();

        instance->createInstance({.applicationName = config.applicationName,
                                  .applicationVersionMajor = config.applicationVersionMajor,
                                  .applicationVersionMinor = config.applicationVersionMinor,
                                  .applicationVersionPatch = config.applicationVersionPatch});
        device->createDevice(*instance);
    }
} // namespace Engine
