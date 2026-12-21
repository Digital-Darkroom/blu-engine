set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER cl)
set(CMAKE_CXX_COMPILER cl)

set(ENGINE_RHI "vulkan")

set(VCPKG_TARGET_TRIPLET "arm64-windows-static-md")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)