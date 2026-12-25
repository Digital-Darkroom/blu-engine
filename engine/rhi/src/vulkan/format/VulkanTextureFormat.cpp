#include "vulkan/format/VulkanTextureFormat.hpp"

#include <format/TextureFormat.hpp>
#include <vulkan/vulkan.hpp>

namespace Engine {
    vk::Format toVkFormat(TextureFormat format) {
        switch (format) {
            case TextureFormat::UNDEFINED:
                return vk::Format::eUndefined;
            case TextureFormat::B8G8R8A8_UNORM:
                return vk::Format::eB8G8R8A8Unorm;
            case TextureFormat::B8G8R8A8_SRGB:
                return vk::Format::eB8G8R8A8Srgb;
            case TextureFormat::R8G8B8A8_UNORM:
                return vk::Format::eR8G8B8A8Unorm;
            case TextureFormat::A2B10G10R10_UNORM_PACK_32:
                return vk::Format::eA2B10G10R10UnormPack32;
            case TextureFormat::R16G16B16A16_SFLOAT:
                return vk::Format::eR16G16B16A16Sfloat;
            case TextureFormat::D32_SFLOAT:
                return vk::Format::eD32Sfloat;
        }
    }

    TextureFormat fromVkFormat(vk::Format format) {
        switch (format) {
            case vk::Format::eUndefined:
                return TextureFormat::UNDEFINED;
            case vk::Format::eB8G8R8A8Unorm:
                return TextureFormat::B8G8R8A8_UNORM;
            case vk::Format::eB8G8R8A8Srgb:
                return TextureFormat::B8G8R8A8_SRGB;
            case vk::Format::eR8G8B8A8Unorm:
                return TextureFormat::R8G8B8A8_UNORM;
            case vk::Format::eA2B10G10R10UnormPack32:
                return TextureFormat::A2B10G10R10_UNORM_PACK_32;
            case vk::Format::eR16G16B16A16Sfloat:
                return TextureFormat::R16G16B16A16_SFLOAT;
            case vk::Format::eD32Sfloat:
                return TextureFormat::D32_SFLOAT;
            default:
                return TextureFormat::UNDEFINED;
        }
    }
} // namespace Engine
