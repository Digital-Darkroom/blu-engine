#pragma once

#include <Application.hpp>
#include <Renderer.hpp>
#include <Window.hpp>

class MXSimApplication : public Engine::Application {
private:
    Engine::Window window;
    Engine::Renderer renderer;

public:
    explicit MXSimApplication(Config config) :
        Engine::Application(config),
        window(Engine::Window::Config{.title = "MX Simulator", .width = 800, .height = 600}) {}

private:
    bool init() override;

    void tick() override;

    void update() override;

    void render() override;

    void shutdown() override;
};
