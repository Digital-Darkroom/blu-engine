#pragma once

namespace Engine {
    class Platform {
      public:
        ~Platform() {
            cleanUp();
        }

        bool init();

        void pollEvents();

        void cleanUp();
    };
} // namespace Engine
