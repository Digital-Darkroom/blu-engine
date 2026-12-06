cmake_minimum_required(VERSION 4.3.0)

project(blu_engine LANGUAGES CXX VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# for windows debug builds
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

file(CREATE_LINK
    ${CMAKE_BINARY_DIR}/compile_commands.json
    ${CMAKE_SOURCE_DIR}/build/compile_commands.json
    SYMBOLIC)

set(ENGINE_RHI "vulkan" CACHE STRING "graphics backend")
set_property(CACHE ENGINE_RHI PROPERTY STRINGS dx12 vulkan metal)
option(ENGINE_SHARED_MODULES "Build modules as shared libraries" OFF)
option(ENGINE_BUILD_EXAMPLES "Build example program(s)" OFF)

if(ENGINE_RHI STREQUAL "metal")
    enable_language(OBJCXX)
endif()

include(EngineModule)
include(Dependencies)

link_libraries($<IF:$<AND:$<BOOL:${ENGINE_SHARED_MODULES}>,$<TARGET_EXISTS:mimalloc>>,mimalloc,$<IF:$<TARGET_EXISTS:mimalloc-static>,mimalloc-static,mimalloc>>)

add_compile_definitions(
    ENGINE_VERSION="${PROJECT_VERSION}"
    ENGINE_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    ENGINE_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    ENGINE_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    ENGINE_RHI_BACKEND="${ENGINE_RHI}"
)

add_subdirectory(engine/core)
add_subdirectory(engine/rhi)
add_subdirectory(engine/render)
# add_subdirectory(engine/scene)
# add_subdirectory(engine/assets)
add_subdirectory(engine/platform)
add_subdirectory(engine/runtime)

if(ENGINE_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

include(Packaging)

