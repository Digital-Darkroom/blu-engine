set(RHI_SOURCES)
set(RHI_BACKEND_DEPS)

# TODO add all RHIs
if(ENGINE_RHI STREQUAL "vulkan")
    set(RHI_SOURCES src/vulkan/instance/VulkanInstance.cpp src/vulkan/device/VulkanDevice.cpp src/vulkan/instance/VulkanInstance.hpp src/vulkan/device/VulkanDevice.hpp src/vulkan/display/VulkanSwapchain.cpp src/vulkan/display/VulkanSwapchain.hpp src/vulkan/command/VulkanCommandList.hpp src/vulkan/command/VulkanCommandList.cpp src/vulkan/display/VulkanFence.hpp src/vulkan/display/VulkanFence.cpp src/vulkan/shader/VulkanShader.hpp src/vulkan/shader/VulkanShader.cpp src/vulkan/VulkanUtils.hpp src/vulkan/pipeline/VulkanPipeline.hpp src/vulkan/pipeline/VulkanPipeline.cpp src/vulkan/pipeline/VulkanPipelineLayout.hpp src/vulkan/pipeline/VulkanPipelineLayout.cpp src/vulkan/format/VulkanTextureFormat.hpp src/vulkan/format/VulkanTextureFormat.cpp src/vulkan/memory/VulkanBuffer.cpp src/vulkan/memory/VulkanBuffer.hpp src/vulkan/descriptor/VulkanDescriptorSetLayout.hpp src/vulkan/descriptor/VulkanDescriptorSetLayout.cpp src/vulkan/descriptor/VulkanDescriptorSet.hpp src/vulkan/descriptor/VulkanDescriptorSet.cpp)
    set(RHI_BACKEND_DEPS Vulkan::Vulkan GPUOpen::VulkanMemoryAllocator)
    set(RHI_COMPILE_DEFS VULKAN_HPP_NO_STRUCT_CONSTRUCTORS)
elseif(ENGINE_RHI STREQUAL "dx12")
    set(RHI_SOURCES src/dx12/instance/Dx12Instance.cpp src/dx12/instance/Dx12Instance.hpp src/dx12/device/Dx12Device.cpp src/dx12/device/Dx12Device.hpp src/dx12/display/Dx12Swapchain.hpp src/dx12/display/Dx12Swapchain.cpp)
    set(RHI_BACKEND_DEPS d3d12 dxgi dxguid)
    set(RHI_COMPILE_DEFS WIN32_LEAN_AND_MEAN NOMINMAX)
elseif(ENGINE_RHI STREQUAL "metal")
    set(RHI_SOURCES src/metal/instance/MetalInstance.mm src/metal/instance/MetalInstance.hpp)
    set(RHI_BACKEND_DEPS )
    set(RHI_COMPILE_DEFS )
endif()

engine_add_module(rhi
    SOURCES ${RHI_SOURCES} 
    PRIVATE_DEPS engine::core SDL3::SDL3 engine::platform glm::glm engine::assets ${RHI_BACKEND_DEPS})

target_compile_definitions(engine_rhi PRIVATE ${RHI_COMPILE_DEFS})