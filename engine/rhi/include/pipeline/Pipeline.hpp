#pragma once

#include <format/TextureFormat.hpp>
#include <pipeline/PipelineLayout.hpp>
#include <shader/Shader.hpp>

#include <cstdint>
#include <memory>
#include <span>

namespace Engine {
    class Pipeline {
      public:
        enum class VertexFormat {
            FLOAT,
            FLOAT2,
            FLOAT3,
            FLOAT4,
            UINT4,
        };

        enum class CullMode {
            NONE,
            FRONT,
            BACK,
        };

        enum class BlendMode {
            DISABLED,
            BLEND,
            ADD,
        };

        struct VertexBinding {
            uint32_t binding = 0;
            uint32_t stride = 0;
        };

        struct VertexAttrbiute {
            uint32_t location = 0;
            uint32_t binding = 0;
            VertexFormat format = VertexFormat::FLOAT3;
            uint32_t offset = 0;
        };

        struct GraphicsPipelineInfo {
            Device& device;
            PipelineLayout& layout;
            std::span<const Shader* const> shaders;
            std::span<const VertexBinding> vertexBindings;
            std::span<const VertexAttrbiute> vertexAttributes;
            std::span<TextureFormat> colorFormats;
            TextureFormat depthFormat;
            BlendMode blendMode = BlendMode::DISABLED;
            CullMode cullMode = CullMode::BACK;
            bool depthTest = true;
            bool depthWrite = true;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        Pipeline();

        ~Pipeline();

        Pipeline(const Pipeline&) = delete;
        Pipeline& operator=(const Pipeline&) = delete;
        Pipeline(Pipeline&&) = delete;
        Pipeline& operator=(Pipeline&&) = delete;

        bool createGraphicsPipeline(const GraphicsPipelineInfo& info);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
