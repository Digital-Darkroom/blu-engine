#pragma once

#include <shader/Shader.hpp>

#include <cstdint>
#include <memory>
#include <span>

namespace Engine {
    class DescriptorSetLayout {
      public:
        enum class DescriptorType {
            UNIFORM_BUFFER,
            STORAGE_BUFFER,
            SAMPLED_IMAGE,
            SAMPLER,
        };

        struct DescriptorBinding {
            uint32_t binding = 0;
            DescriptorType type = DescriptorType::UNIFORM_BUFFER;
            uint32_t count = 1;
            Shader::ShaderStage stage = Shader::ShaderStage::VERTEX;
        };

        struct DescriptorSetLayoutInfo {
            std::span<const DescriptorBinding> bindings;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        DescriptorSetLayout();

        ~DescriptorSetLayout();

        DescriptorSetLayout(const DescriptorSetLayout&) = delete;
        DescriptorSetLayout& operator=(const DescriptorSetLayout&) = delete;
        DescriptorSetLayout(DescriptorSetLayout&&) = delete;
        DescriptorSetLayout& operator=(DescriptorSetLayout&&) = delete;

        bool createDescriptorSetLayout(Device& device, const DescriptorSetLayoutInfo& info);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
