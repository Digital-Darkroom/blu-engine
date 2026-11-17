#pragma once

#include <Application.hpp>

class MXSimApplication : public Engine::Application {
public:
    explicit MXSimApplication(Config config) : Engine::Application(config) {}

private:
    bool init() override;

    void tick() override;

    void update() override;

    void render() override;

    void shutdown() override;
};
