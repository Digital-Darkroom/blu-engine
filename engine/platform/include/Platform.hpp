#pragma once

namespace Engine {
    class Platform {
    public:
        ~Platform() { cleanUp(); }

        bool init();

        bool pollEvents();

        void cleanUp();
    };
} // namespace Engine
