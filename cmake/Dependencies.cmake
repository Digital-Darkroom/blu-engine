find_package(SDL3 CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(mimalloc CONFIG REQUIRED)

if(ENGINE_RHI STREQUAL "vulkan")
    find_package(Vulkan REQUIRED)
elseif(ENGINE_RHI STREQUAL "dx12")
    find_package(directx-headers CONFIG REQUIRED)
endif()