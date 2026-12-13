add_executable(example src/main.cpp src/application/ExampleApplication.cpp)

target_include_directories(example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(example PRIVATE
    VERSION_MAJOR=1
    VERSION_MINOR=0
    VERSION_PATCH=0)

target_link_libraries(example PRIVATE engine::core engine::runtime)

add_custom_command(TARGET example POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:example>/resources"
)