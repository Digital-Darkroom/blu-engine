#pragma once

#include <descriptor/DescriptorSetLayout.hpp>

#include <memory>
#include <span>

namespace Engine {
    class Device;

    class PipelineLayout {
      public:
        struct PipelineLayoutInfo {
            std::span<const DescriptorSetLayout* const> setLayouts;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        PipelineLayout();

        ~PipelineLayout();

        PipelineLayout(const PipelineLayout&) = delete;
        PipelineLayout& operator=(const PipelineLayout&) = delete;
        PipelineLayout(PipelineLayout&&) = delete;
        PipelineLayout& operator=(PipelineLayout&&) = delete;

        bool createPipelineLayout(Device& device, const PipelineLayoutInfo& info);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
