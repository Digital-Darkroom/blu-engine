#include <console/CVar.hpp>
#include <console/CVarRegistry.hpp>

namespace Engine {
    CVarRegistry CVarRegistry::instance{}; // singleton

    /**
     * @brief Initializes all CVars
     */
    void CVarRegistry::init() { registerCVar<bool>("vsync", false); }
} // namespace Engine
