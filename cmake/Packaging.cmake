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

install(FILES
    "${CMAKE_SOURCE_DIR}/LICENSE.txt" DESTINATION .
)

install(FILES
    "${CMAKE_SOURCE_DIR}/THIRD_PARTY_NOTICES.txt" DESTINATION .
)

file(GLOB LICENSE_FILES
    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/share/*/copyright"
)

foreach(license_file IN LISTS LICENSE_FILES)
    get_filename_component(port_dir "${license_file}" DIRECTORY)
    get_filename_component(port_name "${port_dir}" NAME)

    install(FILES
        "${license_file}"
        DESTINATION "third_party_licenses"
        RENAME "${port_name}.txt"
    )
endforeach()
