set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)

set(ENGINE_RHI "vulkan")

set(VCPKG_TARGET_TRIPLET "arm64-linux")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)