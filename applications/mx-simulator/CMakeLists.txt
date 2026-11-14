add_executable(mx-simulator src/main.cpp)

target_link_libraries(mx-simulator PRIVATE engine::runtime)