set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(ENGINE_RHI "vulkan")

set(ANDROID_ABI "arm64-v8a" CACHE STRING "")
set(ANDROID_PLATFORM "android-30" CACHE STRING "")
set(ANDROID_STL "c++_shared" CACHE STRING "")

set(VCPKG_TARGET_TRIPLET "arm64-android")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")

set(ENV{ANDROID_NDK_HOME} "${ANDROID_NDK}")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)