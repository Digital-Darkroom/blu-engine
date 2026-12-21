#pragma once

#include <glm/mat4x4.hpp>

namespace Engine {
    struct alignas(256) FrameUniform {
        glm::mat4 modelView{1};
        glm::mat4 projection{1};
    };
} // namespace Engine
