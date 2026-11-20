#include <Renderer.hpp>
#include <instance/Instance.hpp>
#include <memory>

namespace Engine {
    Renderer::Renderer() = default;

    Renderer::~Renderer() = default;

    void Renderer::init(const Config& config) {
        instance = std::make_unique<Instance>();

        instance->createInstance({.applicationName = config.applicationName,
                                  .applicationVersionMajor = config.applicationVersionMajor,
                                  .applicationVersionMinor = config.applicationVersionMinor,
                                  .applicationVersionPatch = config.applicationVersionPatch});
    }
} // namespace Engine
