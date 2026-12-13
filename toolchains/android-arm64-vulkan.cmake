set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(ENGINE_RHI "vulkan")

set(VCPKG_TARGET_TRIPLET "arm64-ios")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")

include("$ENV{ANDROID_NDK_HOME}/build/cmake/android.toolchain.cmake")
include(${CMAKE_CURRENT_LIST_DIR}/../vcpkg/scripts/buildsystems/vcpkg.cmake)