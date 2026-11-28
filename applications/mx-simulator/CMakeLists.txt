add_executable(mx-simulator src/main.cpp src/MXSimApplication.cpp)

target_include_directories(mx-simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(mx-simulator PRIVATE
    VERSION_MAJOR=1
    VERSION_MINOR=0
    VERSION_PATCH=0)

target_link_libraries(mx-simulator PRIVATE engine::core engine::runtime)