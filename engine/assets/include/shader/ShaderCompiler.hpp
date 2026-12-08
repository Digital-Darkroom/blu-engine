#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace Engine::ShaderCompiler {
    enum class ShaderTarget { GLSL, DXIL, SPIRV, MSL };

    struct ShaderCompileDesc {
        std::string source;
        std::string moduleName = "shader";
        std::string path = "shader.slang";
        std::string entryPoint = "main";
        ShaderTarget target;
    };

    struct ShaderCompileResult {
        bool success = false;
        std::vector<std::byte> byteCode;
        std::string reason;
    };

    ShaderCompileResult compileShader(const ShaderCompileDesc& desc);
} // namespace Engine::ShaderCompiler
