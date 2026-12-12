#pragma once

#include <device/Device.hpp>
#include <memory>
namespace Engine {
    class PipelineLayout {
    public:
        struct PipelineLayoutInfo {
            Device& device;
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

        bool createPipelineLayout(const PipelineLayoutInfo& info);

        Impl* getImpl() { return impl.get(); }

        const Impl* getImpl() const { return impl.get(); }
    };
} // namespace Engine
