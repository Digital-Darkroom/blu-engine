#pragma once

#include <memory>
#include <span>
namespace Engine {
    class Device;

    class Shader {
    public:
        enum class ShaderStage {
            // RASTERIZATION
            VERTEX,
            FRAGMENT,
            GEOMETRY,
            TESSELATION_CONTROL,
            TESSELATION_EVAL,
            TASK,
            MESH,
            // RAY TRACING
            RAYGEN,
            MISS,
            CLOSEST_HIT,
            ANY_HIT,
            INTERSECTION,
            CALLABLE,
            // COMPUTE
            COMPUTE,
            // POST
            POST,
        };

        struct ShaderInfo {
            Device& device;
            ShaderStage stage;
            std::span<std::byte> byteCode;
            const char* entryPoint;
        };

    private:
        struct Impl;

        std::unique_ptr<Impl> impl;
    };
} // namespace Engine
