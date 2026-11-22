set(RHI_SOURCES)
set(RHI_BACKEND_DEPS)

# TODO add all RHIs
if(ENGINE_RHI STREQUAL "vulkan")
    set(RHI_SOURCES src/vulkan/instance/VulkanInstance.cpp src/vulkan/device/VulkanDevice.cpp src/vulkan/instance/VulkanInstance.hpp src/vulkan/device/VulkanDevice.hpp)
    set(RHI_BACKEND_DEPS Vulkan::Vulkan)
elseif(ENGINE_RHI STREQUAL "dx12")
    set(RHI_SOURCES src/dx12/instance/Dx12Instance.cpp)
    set(RHI_BACKEND_DEPS d3d12 dxgi dxguid)
endif()

engine_add_module(rhi
    SOURCES ${RHI_SOURCES} 
    PRIVATE_DEPS engine::core SDL3::SDL3 ${RHI_BACKEND_DEPS})

target_compile_definitions(engine_rhi PRIVATE VULKAN_HPP_NO_STRUCT_CONSTRUCTORS)