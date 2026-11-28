#pragma once

#include <Application.hpp>

class MXSimApplication : public Engine::Application {
public:
    explicit MXSimApplication() :
        Engine::Application({.title = ("MX Simulator"),
                             .versionMajor = VERSION_MAJOR,
                             .versionMinor = VERSION_MINOR,
                             .versionPatch = VERSION_PATCH}) {}

private:
    bool init() override;

    void tick() override;

    void update() override;

    void shutdown() override;
};
