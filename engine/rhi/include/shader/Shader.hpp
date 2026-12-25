#pragma once

#include <filesystem>
#include <memory>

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
        };

        struct ShaderInfo {
            Device& device;
            ShaderStage stage;
            std::filesystem::path shaderFilePath;
            std::string moduleName;
            std::string entryPoint;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        Shader();

        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        Shader(Shader&&) = delete;
        Shader& operator=(Shader&&) = delete;

        bool createShader(const ShaderInfo& shaderInfo);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
