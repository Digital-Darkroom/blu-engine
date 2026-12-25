#pragma once

#include <descriptor/DescriptorSetLayout.hpp>
#include <device/Device.hpp>
#include <memory/Buffer.hpp>

#include <cstdint>
#include <memory>
namespace Engine {
    class DescriptorSet {
      public:
        struct DescriptorSetInfo {
            const DescriptorSetLayout& layout;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        DescriptorSet();

        ~DescriptorSet();

        DescriptorSet(const DescriptorSet&) = delete;
        DescriptorSet& operator=(const DescriptorSet&) = delete;
        DescriptorSet(DescriptorSet&&) = delete;
        DescriptorSet& operator=(DescriptorSet&&) = delete;

        bool createDescriptorSet(Device& device, const DescriptorSetInfo& info);

        void writeBuffer(
            uint32_t binding,
            const Buffer& buffer,
            uint64_t size,
            DescriptorSetLayout::DescriptorType descriptorType
        );

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };
} // namespace Engine
