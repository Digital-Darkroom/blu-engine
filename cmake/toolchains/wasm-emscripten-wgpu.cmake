set(ENGINE_RHI "wgpu")

set(VCPKG_TARGET_TRIPLET "wasm32-emscripten")
list(APPEND VCPKG_MANIFEST_FEATURES "wgpu")
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "$ENV{EMSDK}/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" CACHE STRING "")

include(${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/scripts/buildsystems/vcpkg.cmake)