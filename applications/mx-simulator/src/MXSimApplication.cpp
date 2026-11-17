#include <Logger.hpp>
#include <MXSimApplication.hpp>

bool MXSimApplication::init() {
    Engine::Logger::info("Hello, World!");

    return true;
}

void MXSimApplication::tick() {}

void MXSimApplication::update() {}

void MXSimApplication::render() {}

void MXSimApplication::shutdown() {}
