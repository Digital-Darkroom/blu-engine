#include <shader/ShaderCompiler.hpp>
#include <slang-com-ptr.h>
#include <slang.h>

namespace Engine::ShaderCompiler {
    /**
     * @brief Compiles Slang shader into one of the following: SPIR-V, DXIL, MSL, or GLSL
     *
     * @param desc Shader compiler desc
     * @return Result, success bool, byte code, and status
     */
    ShaderCompileResult compileShader(const ShaderCompileDesc& desc) {
        ShaderCompileResult result;

        Slang::ComPtr<slang::IGlobalSession> globalSession;

        if (SLANG_FAILED(slang::createGlobalSession(globalSession.writeRef()))) {
            result.reason = "Failed to create Slang session";
            return result;
        }


        ShaderTarget target;

        constexpr std::string_view rhiBackend{ENGINE_RHI_BACKEND};

        if constexpr (rhiBackend == "vulkan")
            target = ShaderTarget::SPIRV;
        else if constexpr (rhiBackend == "dx12")
            target = ShaderTarget::DXIL;
        else if constexpr (rhiBackend == "metal")
            target = ShaderTarget::MSL;

        slang::TargetDesc targetDesc{};

        targetDesc.format = target == ShaderTarget::SPIRV  ? SLANG_SPIRV
                            : target == ShaderTarget::DXIL ? SLANG_DXIL
                            : target == ShaderTarget::MSL  ? SLANG_METAL
                                                           : SLANG_WGSL;
        targetDesc.profile = globalSession->findProfile(target == ShaderTarget::SPIRV  ? "spirv_1_6"
                                                        : target == ShaderTarget::DXIL ? "sm_6_10"
                                                        : target == ShaderTarget::MSL
                                                                ? "metallib_4_0"
                                                                : "wgsl_460"); // FIXME find latest version of wgsl

        slang::SessionDesc sessionDesc{};

        sessionDesc.targets = &targetDesc;
        sessionDesc.targetCount = 1;
        sessionDesc.defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_COLUMN_MAJOR;

        if constexpr (rhiBackend == "vulkan") {
            slang::CompilerOptionEntry option{.name = slang::CompilerOptionName::VulkanUseEntryPointName,
                                              .value = {.kind = slang::CompilerOptionValueKind::Int, .intValue0 = 1}};

            sessionDesc.compilerOptionEntries = &option;
            sessionDesc.compilerOptionEntryCount = 1;
        }

        Slang::ComPtr<slang::ISession> session;

        if (SLANG_FAILED(globalSession->createSession(sessionDesc, session.writeRef()))) {
            result.reason = "Failed to create Slang session";
            return result;
        }

        Slang::ComPtr<slang::IBlob> diagnostics;

        slang::IModule* module = session->loadModuleFromSourceString(desc.moduleName.c_str(), "slang.shader",
                                                                     desc.source.c_str(), diagnostics.writeRef());

        if (module == nullptr) {
            result.reason = diagnostics ? static_cast<const char*>(diagnostics->getBufferPointer()) : "";
            return result;
        }

        Slang::ComPtr<slang::IEntryPoint> entryPoint;

        if (SLANG_FAILED(module->findEntryPointByName(desc.entryPoint.c_str(), entryPoint.writeRef()))) {
            result.reason = "Entry point not found: " + desc.entryPoint;
            return result;
        }

        slang::IComponentType* components[] = {module, entryPoint.get()};

        Slang::ComPtr<slang::IComponentType> program;

        if (SLANG_FAILED(
                    session->createCompositeComponentType(components, 2, program.writeRef(), diagnostics.writeRef()))) {
            result.reason = diagnostics ? static_cast<const char*>(diagnostics->getBufferPointer()) : "";
            return result;
        }

        Slang::ComPtr<slang::IComponentType> linkedProgram;

        if (SLANG_FAILED(program->link(linkedProgram.writeRef(), diagnostics.writeRef()))) {
            result.reason = diagnostics ? static_cast<const char*>(diagnostics->getBufferPointer()) : "";
            return result;
        }

        Slang::ComPtr<slang::IBlob> code;

        if (SLANG_FAILED(linkedProgram->getEntryPointCode(0, 0, code.writeRef(), diagnostics.writeRef()))) {
            result.reason = diagnostics ? static_cast<const char*>(diagnostics->getBufferPointer()) : "";
            return result;
        }

        const auto* bytes = static_cast<const std::byte*>(code->getBufferPointer());
        result.byteCode.assign(bytes, bytes + code->getBufferSize());
        result.success = true;

        return result;
    }
} // namespace Engine::ShaderCompiler
