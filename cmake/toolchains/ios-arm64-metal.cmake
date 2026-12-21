set(CMAKE_SYSTEM_NAME iOS)
set(CMAKE_SYSTEM_PROCESSOR arm64)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)

set(ENGINE_RHI "vulkan")

set(VCPKG_TARGET_TRIPLET "arm64-ios")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)