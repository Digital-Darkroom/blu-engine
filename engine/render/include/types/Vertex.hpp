#pragma once

#include <format/TextureFormat.hpp>
#include <glm/glm.hpp>
#include <pipeline/Pipeline.hpp>

#include <array>
#include <cstddef>

namespace Engine {
    struct Vertex {
        glm::vec2 pos;
        glm::vec3 color;

        static Pipeline::VertexBinding getVertexBinding() {
            return {.binding = 0, .stride = sizeof(Vertex)};
        }

        static std::array<Pipeline::VertexAttrbiute, 2> getVertexAttributes() {
            return {
                {{.location = 0,
                  .binding = 0,
                  .format = Pipeline::VertexFormat::FLOAT2,
                  .offset = offsetof(Vertex, pos)},
                 {.location = 1,
                  .binding = 0,
                  .format = Pipeline::VertexFormat::FLOAT3,
                  .offset = offsetof(Vertex, color)}}
            };
        }
    };
} // namespace Engine
