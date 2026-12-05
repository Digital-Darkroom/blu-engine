if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug build install and export skipped")
    return()
endif()

include(CMakePackageConfigHelpers)

install(EXPORT bluEngineTargets
    FILE bluEngineTargets.cmake
    NAMESPACE engine::
    DESTINATION lib/cmake/bluEngine-${ENGINE_RHI}
)

configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/bluEngineConfig.cmake.in
    ${CMAKE_BINARY_DIR}/bluEngine-${ENGINE_RHI}Config.cmake
    INSTALL_DESTINATION lib/cmake/bluEngine-${ENGINE_RHI}
)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/bluEngine-${ENGINE_RHI}ConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_BINARY_DIR}/bluEngine-${ENGINE_RHI}Config.cmake
    ${CMAKE_BINARY_DIR}/bluEngine-${ENGINE_RHI}ConfigVersion.cmake
    DESTINATION lib/cmake/bluEngine-${ENGINE_RHI}
)