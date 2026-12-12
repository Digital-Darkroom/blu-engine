#include "vulkan/shader/VulkanShader.hpp"
#include <device/Device.hpp>
#include <filesystem>
#include <io/FileIO.hpp>
#include <log/Logger.hpp>
#include <memory>
#include <shader/Shader.hpp>
#include <shader/ShaderCompiler.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "vulkan/device/VulkanDevice.hpp"

namespace Engine {
    Shader::Shader() = default;

    Shader::~Shader() = default;

    /**
     * @brief Create Vulkan shader module
     *
     * @param info Shader create info
     * @return False on failure
     */
    bool Shader::createShader(const ShaderInfo& info) {
        auto newImpl = std::make_unique<Impl>();

        newImpl->stage = info.stage;
        newImpl->entryPoint = info.entryPoint;

        const ShaderCompiler::ShaderCompileDesc desc{.source = IO::readFile(info.path),
                                                     .moduleName = info.moduleName,
                                                     .path = info.path,
                                                     .entryPoint = info.entryPoint};

        const auto result = ShaderCompiler::compileShader(desc);

        if (!result.success) {
            Logger::error("Compilation failed for shader: {}, for reason: {}",
                          std::filesystem::absolute(info.shaderFilePath).string(), result.reason);
            return false;
        }

        const vk::ShaderModuleCreateInfo createInfo{
                .codeSize = result.byteCode.size(),
                .pCode = reinterpret_cast<const uint32_t*>(result.byteCode.data()),
        };

        newImpl->module = vk::raii::ShaderModule(info.device.getImpl()->device, createInfo);

        impl = std::move(newImpl);

        return true;
    }
} // namespace Engine
