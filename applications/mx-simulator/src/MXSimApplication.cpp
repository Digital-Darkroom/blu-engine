#include <Logger.hpp>
#include <MXSimApplication.hpp>

bool MXSimApplication::init() {
    window.init();
    renderer.init({.applicationName = "MX Simulator",
                   .applicationVersionMajor = 1,
                   .applicationVersionMinor = 0,
                   .applicationVersionPatch = 0});

    return true;
}

void MXSimApplication::tick() {}

void MXSimApplication::update() {}

void MXSimApplication::render() {}

void MXSimApplication::shutdown() { window.cleanUp(); }
