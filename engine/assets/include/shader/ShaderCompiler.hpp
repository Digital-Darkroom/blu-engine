#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace Engine::ShaderCompiler {
    enum class ShaderTarget {
        WGSL,
        DXIL,
        SPIRV,
        MSL,
    };

    struct ShaderCompileDesc {
        std::string source;
        std::string moduleName = "shader";
        std::string entryPoint = "main";
    };

    struct ShaderCompileResult {
        bool success = false;
        std::vector<std::byte> byteCode;
        std::string reason;
    };

    ShaderCompileResult compileShader(const ShaderCompileDesc& desc);
} // namespace Engine::ShaderCompiler
