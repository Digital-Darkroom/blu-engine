#pragma once

#include <Application.hpp>

class ExampleApplication : public Engine::Application {
public:
    explicit ExampleApplication() :
        Engine::Application({.title = "Test",
                             .versionMajor = VERSION_MAJOR,
                             .versionMinor = VERSION_MINOR,
                             .versionPatch = VERSION_PATCH}) {}

private:
    bool init() override;

    void tick(double fixedDeltaTime) override;

    void update(double deltaTime) override;

    void shutdown() override;
};
