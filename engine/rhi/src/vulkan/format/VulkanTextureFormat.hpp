#include <format/TextureFormat.hpp>
#include <vulkan/vulkan.hpp>

namespace Engine {
    vk::Format toVkFormat(TextureFormat format);

    TextureFormat fromVkFormat(vk::Format format);
} // namespace Engine
