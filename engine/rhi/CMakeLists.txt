set(RHI_SOURCES)
set(RHI_BACKEND_DEPS)

# TODO add all RHIs
if(ENGINE_RHI STREQUAL "vulkan")
    set(RHI_SOURCES src/vulkan/instance/VulkanInstance.cpp)
    set(RHI_BACKEND_DEPS Vulkan::Vulkan)
endif()

engine_add_module(rhi
    SOURCES ${RHI_SOURCES} 
    PRIVATE_DEPS ${RHI_BACKEND_DEPS})

target_compile_definitions(engine_rhi PRIVATE VULKAN_HPP_NO_STRUCT_CONSTRUCTORS)