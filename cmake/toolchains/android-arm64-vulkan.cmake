set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(ENGINE_RHI "vulkan")

set(ANDROID_ABI "arm64-v8a" CACHE STRING "")
set(ANDROID_PLATFORM "android-30" CACHE STRING "")
set(ANDROID_STL "c++_shared" CACHE STRING "")

if(ANDROID_NDK)
    set(_ndk_path "${ANDROID_NDK}")
elseif(DEFINED ENV{ANDROID_NDK_HOME} AND NOT "$ENV{ANDROID_NDK_HOME}" STREQUAL "")
    set(_ndk_path "$ENV{ANDROID_NDK_HOME}")
else()
    message(FATAL_ERROR "ANDROID_NDK_HOME is not set in the environment.")
endif()

set(CMAKE_ANDROID_NDK "${_ndk_path}" CACHE PATH "")
set(ENV{ANDROID_NDK_HOME} "${_ndk_path}")

set(VCPKG_TARGET_TRIPLET "arm64-android")
list(APPEND VCPKG_MANIFEST_FEATURES "vulkan")
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "${_ndk_path}/build/cmake/android.toolchain.cmake" CACHE FILEPATH "")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)