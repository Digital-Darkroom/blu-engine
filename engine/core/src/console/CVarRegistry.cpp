#include <console/CVar.hpp>
#include <console/CVarRegistry.hpp>

#include <cstdint>
#include <string>

namespace Engine {
    CVarRegistry CVarRegistry::instance{}; // singleton

    /**
     * @brief Initializes all CVars
     */
    void CVarRegistry::init() {
        registerCVar<bool>("vsync", false);
        registerCVar<bool>("wireframes", false);
        registerCVar<uint32_t>("max_fps", 60);

        // window
        registerCVar<uint32_t>("window_width", 800);
        registerCVar<uint32_t>("window_height", 600);
        registerCVar<uint32_t>("window_fullscreen_mode",
                               0);                   // 0 = windowed, 1 = windowed fullscreen, 2 = fullscreen
        registerCVar<uint32_t>("window_monitor", 0); // 0 = default
    }
} // namespace Engine
