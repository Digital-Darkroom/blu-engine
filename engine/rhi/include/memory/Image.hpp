#pragma once

#include <device/Device.hpp>
#include <format/TextureFormat.hpp>

#include <cstdint>
#include <memory>
namespace Engine {
    class Image {
      public:
        enum class ImageType {
            TEX_1D,
            TEX_2D,
            TEX_3D,
        };

        enum class ImageUsage : uint32_t {
            NONE = 0,
            TRANSFER_SRC = 1 << 0,
            TRANSFER_DST = 1 << 1,
            SAMPLED = 1 << 2,
            STORAGE = 1 << 3,
            COLOR_ATTACHMENT = 1 << 4,
            DEPTH_STENCIL_ATTACHMENT = 1 << 5,
        };

        enum class ImageFlags : uint32_t {
            NONE = 0,
            CUBE_COMPAT = 1 << 0,
            MUTABLE = 1 << 1,
        };

        struct ImageInfo {
            uint32_t width = 1;
            uint32_t height = 1;
            uint32_t depth = 1;
            uint32_t mipLevels = 1;
            uint32_t arrayLayers = 1;
            uint32_t sampleCount = 1;
            ImageType type = ImageType::TEX_2D;
            TextureFormat format = TextureFormat::R8G8B8A8_UNORM;
            ImageUsage usage = ImageUsage::NONE;
            ImageFlags flags = ImageFlags::NONE;
        };

      private:
        struct Impl;

        std::unique_ptr<Impl> impl;

      public:
        Image();

        ~Image();

        Image(const Image&) = delete;
        Image& operator=(const Image&) = delete;
        Image(Image&&) = delete;
        Image& operator=(Image&&) = delete;

        bool createImage(Device& device, const ImageInfo& info);

        Impl* getImpl() {
            return impl.get();
        }

        const Impl* getImpl() const {
            return impl.get();
        }
    };

    inline constexpr Image::ImageUsage operator|(Image::ImageUsage a, Image::ImageUsage b) {
        return static_cast<Image::ImageUsage>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
    }

    inline constexpr Image::ImageUsage operator&(Image::ImageUsage a, Image::ImageUsage b) {
        return static_cast<Image::ImageUsage>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
    }

    inline constexpr Image::ImageFlags operator|(Image::ImageFlags a, Image::ImageFlags b) {
        return static_cast<Image::ImageFlags>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
    }

    inline constexpr Image::ImageFlags operator&(Image::ImageFlags a, Image::ImageFlags b) {
        return static_cast<Image::ImageFlags>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
    }
} // namespace Engine
