add_executable(mx-simulator src/main.cpp src/MXSimApplication.cpp)

target_include_directories(mx-simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(mx-simulator PRIVATE engine::core engine::runtime engine::platform engine::render)