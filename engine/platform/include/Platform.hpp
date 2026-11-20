#pragma once

namespace Engine {
    class Platform {
    public:
        bool init();

        bool pollEvents();

        void cleanUp();
    };
} // namespace Engine
