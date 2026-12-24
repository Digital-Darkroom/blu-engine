set(SOURCES src/main.cpp src/application/ExampleApplication.cpp)

if(ANDROID)
    add_library(example SHARED ${SOURCES})
    set_target_properties(example PROPERTIES OUTPUT_NAME "main")
else()
    add_executable(example ${SOURCES})
endif()

target_include_directories(example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(example PRIVATE
    VERSION_MAJOR=1
    VERSION_MINOR=0
    VERSION_PATCH=0)

target_link_libraries(example PRIVATE engine::core engine::runtime)

set(RESOURCES "${CMAKE_CURRENT_SOURCE_DIR}/resources")

if(EMSCRIPTEN OR ANDROID OR IOS)
    find_program(SLANGC_EXECUTABLE slangc REQUIRED NO_CMAKE_FIND_ROOT_PATH)

    if(ANDROID)
        set(SLANG_FLAGS -target spirv -profile spirv_1_6 -fvk-use-entrypoint-name)
    elseif(IOS)
        set(SLANG_FLAGS -target metal -profile metallib_4_0)
    elseif(EMSCRIPTEN)
        set(SLANG_FLAGS -target wgsl -profile wgsl)
    endif()

    set(STAGING "${CMAKE_CURRENT_BINARY_DIR}/staging")
    set(STAGING_OUTPUTS "")
    file(GLOB_RECURSE RESOURCE_FILES CONFIGURE_DEPENDS "${RESOURCES}/*")

    foreach(RESOURCE_FILE IN LISTS RESOURCE_FILES)
        file(RELATIVE_PATH REL_PATH "${RESOURCES}" "${RESOURCE_FILE}")
        set(OUT_FILE "${STAGING}/${REL_PATH}")
        get_filename_component(OUT_DIR "${OUT_FILE}" DIRECTORY)

        if(RESOURCE_FILE MATCHES "\\.slang$")
            add_custom_command(
                OUTPUT "${OUT_FILE}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${OUT_DIR}"
                COMMAND "${SLANGC_EXECUTABLE}" "${RESOURCE_FILE}"
                    ${SLANG_FLAGS}
                    -matrix-layout-column-major
                    -I "${RESOURCES}"
                    -o "${OUT_FILE}" 
                DEPENDS "${RESOURCE_FILE}"
                COMMENT "Compiling: ${REL_PATH}"
                VERBATIM
            )
        else()
            add_custom_command(
                OUTPUT "${OUT_FILE}"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${OUT_DIR}" 
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${RESOURCE_FILE}" "${OUT_FILE}"
                DEPENDS "${RESOURCE_FILE}"
                VERBATIM
            )
        endif()

        list(APPEND STAGING_OUTPUTS "${OUT_FILE}")
    endforeach()

    add_custom_target(resources DEPENDS ${STAGING_OUTPUTS})
    add_dependencies(example resources)
    
    if(EMSCRIPTEN)
        target_link_options(example PRIVATE
            "SHELL:--preload-file ${STAGING}@resources"
        )
    elseif(ANDROID)
        set(ANDROID_ASSETS_DIR "${CMAKE_SOURCE_DIR}/examples/android/app/src/main/assets/resources")
        
        add_custom_command(TARGET example POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ANDROID_ASSETS_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
                "${STAGING}"
                "${ANDROID_ASSETS_DIR}"
        )
    else()
        add_custom_command(TARGET example POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
                "${STAGING}"
                "$<TARGET_FILE_DIR:example>/resources"
        )
    endif()
else()
    add_custom_command(TARGET example POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${RESOURCES}"
            "$<TARGET_FILE_DIR:example>/resources"
    )
endif()
