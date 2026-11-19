engine_add_module(platform
    SOURCES src/Window.cpp src/Platform.cpp
    PRIVATE_DEPS SDL3::SDL3 engine::core)